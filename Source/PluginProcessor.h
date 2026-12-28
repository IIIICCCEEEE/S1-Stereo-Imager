#pragma once
#include <JuceHeader.h>
#include <array>
#include <atomic>

class S1StereoImagerAudioProcessor : public juce::AudioProcessor
{
public:
    S1StereoImagerAudioProcessor();
    ~S1StereoImagerAudioProcessor() override = default;

    void prepareToPlay(double sampleRate, int samplesPerBlock) override;
    void releaseResources() override {}
    void processBlock(juce::AudioBuffer<float>&, juce::MidiBuffer&) override;
    juce::AudioProcessorEditor* createEditor() override;
    bool hasEditor() const override { return true; }
    const juce::String getName() const override { return "S1 Stereo Imager"; }
    bool acceptsMidi() const override { return false; }
    bool producesMidi() const override { return false; }
    bool isMidiEffect() const override { return false; }
    double getTailLengthSeconds() const override { return 0.0; }
    int getNumPrograms() override { return 1; }
    int getCurrentProgram() override { return 0; }
    void setCurrentProgram(int) override {}
    const juce::String getProgramName(int) override { return {}; }
    void changeProgramName(int, const juce::String&) override {}
    void getStateInformation(juce::MemoryBlock&) override;
    void setStateInformation(const void*, int) override;

    juce::AudioProcessorValueTreeState parameters;
    static juce::AudioProcessorValueTreeState::ParameterLayout createParameterLayout();

    static constexpr int scopeSize = 1024;
    std::array<float, scopeSize> scopeL{};
    std::array<float, scopeSize> scopeR{};
    std::atomic<int> scopeWritePos { 0 };
    std::atomic<float> correlation { 0.0f };

    std::atomic<float> meterLeftDb { -60.0f };
    std::atomic<float> meterRightDb { -60.0f };
    std::atomic<bool> inputModeMS { false };
    std::atomic<bool> meterModeMS { false };
    std::atomic<bool> invertL { false };
    std::atomic<bool> swapLR { false };
    std::atomic<bool> invertR { false };

private:
    juce::dsp::LinkwitzRileyFilter<float> lowPassL, lowPassR;
    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(S1StereoImagerAudioProcessor)
};

