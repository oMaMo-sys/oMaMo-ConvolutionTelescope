// oMaMo - Convolution Telescope FIR
// PluginProcessor.h — P0 sound engine
//
// Audio thread: records input into a ring buffer, runs the convolution, mixes.
// IR thread: every 250 ms (Live) or when a knob moves, cuts a window out of the
// ring buffer, pitches it, fades and normalises it, and hands it to the convolver.

#pragma once

#include <juce_audio_processors/juce_audio_processors.h>
#include <juce_audio_utils/juce_audio_utils.h>
#include <juce_dsp/juce_dsp.h>

class TelescopeProcessor : public juce::AudioProcessor
{
public:
    TelescopeProcessor();
    ~TelescopeProcessor() override;

    void prepareToPlay (double sampleRate, int samplesPerBlock) override;
    void releaseResources() override;
    bool isBusesLayoutSupported (const BusesLayout& layouts) const override;

    void processBlock (juce::AudioBuffer<float>&, juce::MidiBuffer&) override;
    using AudioProcessor::processBlock;

    juce::AudioProcessorEditor* createEditor() override;
    bool hasEditor() const override { return true; }

    const juce::String getName() const override { return "Convolution Telescope FIR"; }
    bool acceptsMidi() const override { return false; }
    bool producesMidi() const override { return false; }
    bool isMidiEffect() const override { return false; }
    double getTailLengthSeconds() const override { return 1.0; }

    int getNumPrograms() override { return 1; }
    int getCurrentProgram() override { return 0; }
    void setCurrentProgram (int) override {}
    const juce::String getProgramName (int) override { return {}; }
    void changeProgramName (int, const juce::String&) override {}

    void getStateInformation (juce::MemoryBlock& destData) override;
    void setStateInformation (const void* data, int sizeInBytes) override;

    static juce::AudioProcessorValueTreeState::ParameterLayout createLayout();

    juce::AudioProcessorValueTreeState apvts;

    static constexpr double captureSeconds = 4.0;
    static constexpr double maxIrSeconds = 1.0;
    static constexpr int liveRefreshMs = 250;

private:
    class IrThread : public juce::Thread
    {
    public:
        explicit IrThread (TelescopeProcessor& o) : juce::Thread ("Telescope IR"), owner (o) {}
        void run() override;
    private:
        TelescopeProcessor& owner;
    };

    void buildAndLoadIr();
    void loadIdentityIr();

    // Parameters
    std::atomic<float>* modeParam = nullptr;     // 0 Live, 1 Freeze, 2 Auto (Auto = Live until P1)
    std::atomic<float>* positionParam = nullptr; // 0 = newest audio, 1 = oldest
    std::atomic<float>* lengthParam = nullptr;   // ms
    std::atomic<float>* pitchParam = nullptr;    // semitones
    std::atomic<float>* mixParam = nullptr;      // %
    std::atomic<float>* outputParam = nullptr;   // dB

    // Capture ring buffer: written by the audio thread, read by the IR thread
    juce::AudioBuffer<float> ring;
    std::atomic<int> writePos { 0 };
    std::atomic<int> samplesCaptured { 0 };

    juce::dsp::Convolution convolution { juce::dsp::Convolution::NonUniform { 512 } };
    juce::AudioBuffer<float> dryBuffer;
    juce::SmoothedValue<float> mixSmoothed { 1.0f };
    juce::SmoothedValue<float> gainSmoothed { 1.0f };

    double currentSampleRate = 48000.0;
    std::atomic<bool> prepared { false };
    IrThread irThread { *this };

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (TelescopeProcessor)
};
