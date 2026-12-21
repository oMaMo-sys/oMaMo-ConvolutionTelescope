// oMaMo - Convolution Telescope FIR
// RenderTest.cpp — runs the processor without a host and checks the output.
//
// Catches the problems that would otherwise only show up in Ableton:
// NaN/inf output, runaway levels, sound that never decays, broken state recall,
// and crashes at unusual sample rates or block sizes.
// Exit code 0 = pass, 1 = fail. Every failure prints a line starting "FAIL:".

#include "PluginProcessor.h"
#include <cmath>
#include <iostream>

static int failures = 0;

static void check (bool ok, const juce::String& what)
{
    if (! ok)
    {
        std::cerr << "FAIL: " << what << std::endl;
        ++failures;
    }
}

static bool allFinite (const juce::AudioBuffer<float>& b)
{
    for (int ch = 0; ch < b.getNumChannels(); ++ch)
        for (int i = 0; i < b.getNumSamples(); ++i)
            if (! std::isfinite (b.getSample (ch, i)))
                return false;
    return true;
}

static void setAllParams (TelescopeProcessor& p, juce::Random* rng)
{
    for (auto* param : p.getParameters())
        param->setValueNotifyingHost (rng != nullptr ? rng->nextFloat() : param->getDefaultValue());
}

static void runSession (double sampleRate, int blockSize)
{
    const auto tag = juce::String (sampleRate) + " Hz / " + juce::String (blockSize) + " samples";
    juce::Random rng (1234);

    TelescopeProcessor p;
    p.setPlayConfigDetails (2, 2, sampleRate, blockSize);
    p.prepareToPlay (sampleRate, blockSize);

    juce::AudioBuffer<float> buffer (2, blockSize);
    juce::MidiBuffer midi;

    // 2 s of noise with parameters fuzzed every 8 blocks
    const int noiseBlocks = juce::jmax (1, (int) (sampleRate * 2.0 / blockSize));
    float peak = 0.0f;
    for (int b = 0; b < noiseBlocks; ++b)
    {
        for (int ch = 0; ch < 2; ++ch)
            for (int i = 0; i < blockSize; ++i)
                buffer.setSample (ch, i, (rng.nextFloat() * 2.0f - 1.0f) * 0.5f);

        if (b % 8 == 0)
            setAllParams (p, &rng);

        p.processBlock (buffer, midi);
        if (b == noiseBlocks / 2)
            juce::Thread::sleep (300); // let the IR thread capture a slice (test runs faster than real time)

        if (! allFinite (buffer))
        {
            check (false, "NaN or inf in output during noise (" + tag + ", block " + juce::String (b) + ")");
            return;
        }
        peak = juce::jmax (peak, buffer.getMagnitude (0, blockSize));
    }
    check (peak < 20.0f, "output level ran away: peak " + juce::String (peak) + " (" + tag + ")");
    check (peak > 1.0e-4f, "output is silent with noise input (" + tag + ")");

    // Silence in must decay to silence out (tail is at most a few seconds)
    setAllParams (p, nullptr);
    const int silentBlocks = juce::jmax (1, (int) (sampleRate * 4.0 / blockSize));
    float lastPeak = 0.0f;
    for (int b = 0; b < silentBlocks; ++b)
    {
        buffer.clear();
        p.processBlock (buffer, midi);
        if (! allFinite (buffer))
        {
            check (false, "NaN or inf in output during silence (" + tag + ")");
            return;
        }
        lastPeak = buffer.getMagnitude (0, blockSize);
    }
    check (lastPeak < 1.0e-4f, "output does not decay to silence: " + juce::String (lastPeak) + " (" + tag + ")");

    p.releaseResources();
}

static void setParam (TelescopeProcessor& p, const char* id, float value)
{
    auto* param = p.apvts.getParameter (id);
    param->setValueNotifyingHost (param->convertTo0to1 (value));
}

// A sine through a slice of itself is the worst case for resonance
static void testTonalSafety()
{
    const double sr = 48000.0;
    const int bs = 256;
    TelescopeProcessor p;
    p.setPlayConfigDetails (2, 2, sr, bs);
    p.prepareToPlay (sr, bs);
    setParam (p, "length", 1000.0f);
    setParam (p, "mix", 100.0f);
    setParam (p, "output", 12.0f);

    juce::AudioBuffer<float> buffer (2, bs);
    juce::MidiBuffer midi;
    double phase = 0.0;
    float peak = 0.0f;
    const int blocks = (int) (sr * 3.0 / bs);
    for (int b = 0; b < blocks; ++b)
    {
        for (int i = 0; i < bs; ++i, phase += 2.0 * juce::MathConstants<double>::pi * 440.0 / sr)
            for (int ch = 0; ch < 2; ++ch)
                buffer.setSample (ch, i, 0.5f * (float) std::sin (phase));
        p.processBlock (buffer, midi);
        if (b % (blocks / 6) == 0)
            juce::Thread::sleep (100);
        if (b > blocks / 2)
            peak = juce::jmax (peak, buffer.getMagnitude (0, bs));
    }
    check (allFinite (buffer), "NaN or inf with tonal input");
    // 0.5 input, +12 dB output knob, at most +12 dB from the slice => about 8.0 worst case
    check (peak < 10.0f, "tonal input resonates too loud: peak " + juce::String (peak));
    p.releaseResources();
}

// CPU of the audio thread at 48 kHz / 128 samples with the longest slice in Live mode
static void testCpu()
{
    const double sr = 48000.0;
    const int bs = 128;
    TelescopeProcessor p;
    p.setPlayConfigDetails (2, 2, sr, bs);
    p.prepareToPlay (sr, bs);
    setParam (p, "length", 1000.0f);
    setParam (p, "mix", 100.0f);

    juce::AudioBuffer<float> buffer (2, bs);
    juce::MidiBuffer midi;
    juce::Random rng (7);
    auto fill = [&] { for (int ch = 0; ch < 2; ++ch) for (int i = 0; i < bs; ++i) buffer.setSample (ch, i, rng.nextFloat() - 0.5f); };

    for (int b = 0; b < (int) (sr * 1.5 / bs); ++b) { fill(); p.processBlock (buffer, midi); }
    juce::Thread::sleep (600); // let a 1 s IR get built and loaded

    const int blocks = (int) (sr * 10.0 / bs);
    const auto t0 = juce::Time::getMillisecondCounterHiRes();
    for (int b = 0; b < blocks; ++b) { fill(); p.processBlock (buffer, midi); }
    const double ms = juce::Time::getMillisecondCounterHiRes() - t0;
    const double percent = 100.0 * ms / 10000.0;

    std::cout << "CPU: " << juce::String (percent, 2) << "% of one core (48 kHz / 128, 1 s slice, Live)" << std::endl;
    check (percent < 25.0, "CPU too high: " + juce::String (percent, 2) + "% of one core");
    p.releaseResources();
}

static void testStateRecall()
{
    juce::Random rng (99);
    TelescopeProcessor a;
    setAllParams (a, &rng);

    juce::MemoryBlock state;
    a.getStateInformation (state);

    TelescopeProcessor b;
    b.setStateInformation (state.getData(), (int) state.getSize());

    auto pa = a.getParameters();
    auto pb = b.getParameters();
    check (pa.size() == pb.size(), "parameter count differs after state recall");
    for (int i = 0; i < juce::jmin (pa.size(), pb.size()); ++i)
        check (std::abs (pa[i]->getValue() - pb[i]->getValue()) < 1.0e-3f,
               "parameter '" + pa[i]->getName (64) + "' not restored by state recall");
}

int main()
{
    juce::ScopedJuceInitialiser_GUI juceInit;

    for (double sr : { 44100.0, 48000.0, 96000.0 })
        for (int bs : { 1, 64, 128, 512, 2048 })
            runSession (sr, bs);

    testStateRecall();
    testTonalSafety();
    testCpu();

    if (failures == 0)
    {
        std::cout << "RENDER TEST PASSED" << std::endl;
        return 0;
    }
    std::cout << "RENDER TEST FAILED: " << failures << " problem(s)" << std::endl;
    return 1;
}
