// oMaMo - Convolution Telescope FIR
// PluginProcessor.cpp — P0 sound engine

#include "PluginProcessor.h"

TelescopeProcessor::TelescopeProcessor()
    : AudioProcessor (BusesProperties()
                          .withInput ("Input", juce::AudioChannelSet::stereo(), true)
                          .withOutput ("Output", juce::AudioChannelSet::stereo(), true)),
      apvts (*this, nullptr, "PARAMS", createLayout())
{
    modeParam = apvts.getRawParameterValue ("mode");
    positionParam = apvts.getRawParameterValue ("position");
    lengthParam = apvts.getRawParameterValue ("length");
    pitchParam = apvts.getRawParameterValue ("pitch");
    mixParam = apvts.getRawParameterValue ("mix");
    outputParam = apvts.getRawParameterValue ("output");
}

TelescopeProcessor::~TelescopeProcessor()
{
    irThread.stopThread (2000);
}

juce::AudioProcessorValueTreeState::ParameterLayout TelescopeProcessor::createLayout()
{
    using namespace juce;
    AudioProcessorValueTreeState::ParameterLayout layout;

    // Auto is reserved now so adding it later doesn't shift saved values (P0: behaves like Live)
    layout.add (std::make_unique<AudioParameterChoice> (
        ParameterID { "mode", 1 }, "Mode", StringArray { "Live", "Freeze", "Auto" }, 0));

    layout.add (std::make_unique<AudioParameterFloat> (
        ParameterID { "position", 1 }, "Position", NormalisableRange<float> (0.0f, 1.0f, 0.001f), 0.0f));

    NormalisableRange<float> lengthRange (20.0f, 1000.0f, 1.0f);
    lengthRange.setSkewForCentre (200.0f);
    layout.add (std::make_unique<AudioParameterFloat> (
        ParameterID { "length", 1 }, "Length", lengthRange, 250.0f,
        AudioParameterFloatAttributes().withLabel ("ms")));

    layout.add (std::make_unique<AudioParameterFloat> (
        ParameterID { "pitch", 1 }, "Pitch", NormalisableRange<float> (-24.0f, 24.0f, 0.01f), 0.0f,
        AudioParameterFloatAttributes().withLabel ("st")));

    layout.add (std::make_unique<AudioParameterFloat> (
        ParameterID { "mix", 1 }, "Mix", NormalisableRange<float> (0.0f, 100.0f, 0.1f), 50.0f,
        AudioParameterFloatAttributes().withLabel ("%")));

    layout.add (std::make_unique<AudioParameterFloat> (
        ParameterID { "output", 1 }, "Output", NormalisableRange<float> (-24.0f, 12.0f, 0.1f), 0.0f,
        AudioParameterFloatAttributes().withLabel ("dB")));

    return layout;
}

void TelescopeProcessor::prepareToPlay (double sampleRate, int samplesPerBlock)
{
    irThread.stopThread (2000);
    prepared = false;

    currentSampleRate = sampleRate;
    const int numCh = juce::jmax (1, getTotalNumOutputChannels());
    const int maxBlock = juce::jmax (1, samplesPerBlock);

    ring.setSize (2, (int) std::ceil (sampleRate * captureSeconds));
    ring.clear();
    writePos = 0;
    samplesCaptured = 0;

    dryBuffer.setSize (numCh, maxBlock);

    convolution.prepare ({ sampleRate, (juce::uint32) maxBlock, (juce::uint32) numCh });
    convolution.reset();
    loadIdentityIr();
    setLatencySamples (convolution.getLatency());

    mixSmoothed.reset (sampleRate, 0.05);
    gainSmoothed.reset (sampleRate, 0.05);
    mixSmoothed.setCurrentAndTargetValue (mixParam->load() / 100.0f);
    gainSmoothed.setCurrentAndTargetValue (juce::Decibels::decibelsToGain (outputParam->load()));

    prepared = true;
    irThread.startThread();
}

void TelescopeProcessor::releaseResources()
{
    irThread.stopThread (2000);
    prepared = false;
}

bool TelescopeProcessor::isBusesLayoutSupported (const BusesLayout& layouts) const
{
    const auto& out = layouts.getMainOutputChannelSet();
    if (out != juce::AudioChannelSet::mono() && out != juce::AudioChannelSet::stereo())
        return false;
    return layouts.getMainInputChannelSet() == out;
}

void TelescopeProcessor::loadIdentityIr()
{
    // A single click: output = input until the first slice is captured
    juce::AudioBuffer<float> ir (2, 1);
    ir.setSample (0, 0, 1.0f);
    ir.setSample (1, 0, 1.0f);
    convolution.loadImpulseResponse (std::move (ir), currentSampleRate,
                                     juce::dsp::Convolution::Stereo::yes,
                                     juce::dsp::Convolution::Trim::no,
                                     juce::dsp::Convolution::Normalise::no);
}

void TelescopeProcessor::processBlock (juce::AudioBuffer<float>& buffer, juce::MidiBuffer&)
{
    juce::ScopedNoDenormals noDenormals;

    const int numIn = getTotalNumInputChannels();
    const int numOut = getTotalNumOutputChannels();
    const int numSamples = buffer.getNumSamples();

    for (int ch = numIn; ch < numOut; ++ch)
        buffer.clear (ch, 0, numSamples);

    if (! prepared || numSamples == 0 || numOut == 0)
        return;

    const int numCh = juce::jmin (numOut, dryBuffer.getNumChannels(), buffer.getNumChannels());

    // 1. Record input (Freeze stops recording, so the slice stays put)
    if ((int) modeParam->load() != 1 && numIn > 0)
    {
        const int size = ring.getNumSamples();
        const int wp = writePos.load();
        for (int ch = 0; ch < ring.getNumChannels(); ++ch)
        {
            const float* src = buffer.getReadPointer (juce::jmin (ch, numIn - 1));
            float* dst = ring.getWritePointer (ch);
            for (int i = 0; i < numSamples; ++i)
                dst[(wp + i) % size] = src[i];
        }
        writePos = (wp + numSamples) % size;
        samplesCaptured = juce::jmin (size, samplesCaptured.load() + numSamples);
    }

    mixSmoothed.setTargetValue (mixParam->load() / 100.0f);
    gainSmoothed.setTargetValue (juce::Decibels::decibelsToGain (outputParam->load()));

    // 2. Convolve and mix, in chunks no bigger than what prepareToPlay allocated
    const int chunk = dryBuffer.getNumSamples();
    juce::dsp::AudioBlock<float> fullBlock (buffer);

    for (int start = 0; start < numSamples; start += chunk)
    {
        const int len = juce::jmin (chunk, numSamples - start);

        for (int ch = 0; ch < numCh; ++ch)
            dryBuffer.copyFrom (ch, 0, buffer, ch, start, len);

        auto sub = fullBlock.getSubBlock ((size_t) start, (size_t) len).getSubsetChannelBlock (0, (size_t) numCh);
        convolution.process (juce::dsp::ProcessContextReplacing<float> (sub));

        for (int i = 0; i < len; ++i)
        {
            const float m = mixSmoothed.getNextValue();
            const float g = gainSmoothed.getNextValue();
            for (int ch = 0; ch < numCh; ++ch)
            {
                float* out = buffer.getWritePointer (ch, start);
                const float dry = dryBuffer.getSample (ch, i);
                out[i] = (dry * (1.0f - m) + out[i] * m) * g;
            }
        }
    }
}

//==============================================================================
void TelescopeProcessor::IrThread::run()
{
    float lastPos = -1.0f, lastLen = -1.0f, lastPitch = -100.0f;
    juce::uint32 lastBuild = 0;

    while (! threadShouldExit())
    {
        wait (20);
        if (! owner.prepared)
            continue;

        const float pos = owner.positionParam->load();
        const float len = owner.lengthParam->load();
        const float pitch = owner.pitchParam->load();
        const bool live = (int) owner.modeParam->load() != 1;
        const bool changed = std::abs (pos - lastPos) > 1.0e-4f || std::abs (len - lastLen) > 0.5f
                          || std::abs (pitch - lastPitch) > 0.005f;

        const auto now = juce::Time::getMillisecondCounter();
        const juce::uint32 interval = changed ? 50u : (juce::uint32) liveRefreshMs;

        if ((changed || live) && now - lastBuild >= interval)
        {
            owner.buildAndLoadIr();
            lastBuild = now;
            lastPos = pos;
            lastLen = len;
            lastPitch = pitch;
        }
    }
}

// Runs on the IR thread only (allocation is fine here, never on the audio thread)
void TelescopeProcessor::buildAndLoadIr()
{
    const int ringSize = ring.getNumSamples();
    const double sr = currentSampleRate;
    const int available = juce::jmin (samplesCaptured.load(), ringSize);

    int srcLen = juce::jmin ((int) (lengthParam->load() * 0.001 * sr), available);
    if (srcLen < (int) (0.01 * sr))
        return; // not enough audio captured yet

    const int offset = (int) (positionParam->load() * (float) (available - srcLen));
    const int wp = writePos.load();
    const int start = ((wp - offset - srcLen) % ringSize + ringSize) % ringSize;

    // Pitch by resampling: up = shorter slice, down = longer (capped at 1 s)
    const double ratio = std::pow (2.0, pitchParam->load() / 12.0);
    const int outLen = juce::jlimit (1, (int) (maxIrSeconds * sr), (int) (srcLen / ratio));

    juce::AudioBuffer<float> ir (2, outLen);
    for (int ch = 0; ch < 2; ++ch)
    {
        const float* src = ring.getReadPointer (ch);
        float* dst = ir.getWritePointer (ch);
        for (int i = 0; i < outLen; ++i)
        {
            const double p = i * ratio;
            const int i0 = (int) p;
            if (i0 + 1 >= srcLen) { dst[i] = 0.0f; continue; }
            const float frac = (float) (p - i0);
            const float s0 = src[(start + i0) % ringSize];
            const float s1 = src[(start + i0 + 1) % ringSize];
            dst[i] = s0 + frac * (s1 - s0);
        }

        // Short fade in, long fade out: no click at the start, smooth tail
        const int fadeIn = juce::jmin (outLen / 4, (int) (0.003 * sr));
        const int fadeOut = outLen / 4;
        for (int i = 0; i < fadeIn; ++i)
            dst[i] *= (float) i / (float) fadeIn;
        for (int i = 0; i < fadeOut; ++i)
            dst[outLen - 1 - i] *= (float) i / (float) fadeOut;
    }

    // Loudness: unit energy, but never boost any frequency more than +12 dB
    // (tonal slices would otherwise resonate with tonal input and blow up)
    double energy = 0.0;
    for (int ch = 0; ch < 2; ++ch)
        for (int i = 0; i < outLen; ++i)
            energy += (double) ir.getSample (ch, i) * ir.getSample (ch, i);
    if (energy < 1.0e-9)
        return; // silent slice: keep the current IR

    float peakMag = 0.0f;
    {
        const int order = juce::jmax (1, (int) std::ceil (std::log2 ((double) outLen)));
        juce::dsp::FFT fft (order);
        std::vector<float> data ((size_t) (2 << order), 0.0f);
        for (int ch = 0; ch < 2; ++ch)
        {
            std::fill (data.begin(), data.end(), 0.0f);
            std::copy (ir.getReadPointer (ch), ir.getReadPointer (ch) + outLen, data.begin());
            fft.performFrequencyOnlyForwardTransform (data.data(), true);
            for (int k = 0; k <= (1 << order) / 2; ++k)
                peakMag = juce::jmax (peakMag, data[(size_t) k]);
        }
    }

    float gain = (float) (1.0 / std::sqrt (energy / 2.0));
    if (peakMag > 0.0f)
        gain = juce::jmin (gain, 4.0f / peakMag);
    ir.applyGain (gain);

    convolution.loadImpulseResponse (std::move (ir), sr,
                                     juce::dsp::Convolution::Stereo::yes,
                                     juce::dsp::Convolution::Trim::no,
                                     juce::dsp::Convolution::Normalise::no);
}

//==============================================================================
juce::AudioProcessorEditor* TelescopeProcessor::createEditor()
{
    // Plain generic knobs until the sound is approved; Figma UI comes later
    return new juce::GenericAudioProcessorEditor (*this);
}

void TelescopeProcessor::getStateInformation (juce::MemoryBlock& destData)
{
    if (auto xml = apvts.copyState().createXml())
        copyXmlToBinary (*xml, destData);
}

void TelescopeProcessor::setStateInformation (const void* data, int sizeInBytes)
{
    if (auto xml = getXmlFromBinary (data, sizeInBytes))
        if (xml->hasTagName (apvts.state.getType()))
            apvts.replaceState (juce::ValueTree::fromXml (*xml));
}

juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter()
{
    return new TelescopeProcessor();
}
