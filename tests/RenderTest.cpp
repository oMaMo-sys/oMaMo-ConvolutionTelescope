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

        if (! allFinite (buffer))
        {
            check (false, "NaN or inf in output during noise (" + tag + ", block " + juce::String (b) + ")");
            return;
        }
        peak = juce::jmax (peak, buffer.getMagnitude (0, blockSize));
    }
    check (peak < 8.0f, "output level ran away: peak " + juce::String (peak) + " (" + tag + ")");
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

    if (failures == 0)
    {
        std::cout << "RENDER TEST PASSED" << std::endl;
        return 0;
    }
    std::cout << "RENDER TEST FAILED: " << failures << " problem(s)" << std::endl;
    return 1;
}
