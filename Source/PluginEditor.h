#pragma once
#include "PluginProcessor.h"

class ClassicS1LookAndFeel : public juce::LookAndFeel_V4
{
public:
    void drawLinearSlider(juce::Graphics&, int x, int y, int width, int height,
                          float sliderPos, float minSliderPos, float maxSliderPos,
                          const juce::Slider::SliderStyle, juce::Slider&) override;
    void drawButtonBackground(juce::Graphics&, juce::Button&, const juce::Colour&,
                              bool shouldDrawButtonAsHighlighted, bool shouldDrawButtonAsDown) override;
    void drawButtonText(juce::Graphics&, juce::TextButton&, bool, bool) override;
};

class S1StereoImagerAudioProcessorEditor : public juce::AudioProcessorEditor,
                                           private juce::Timer
{
public:
    explicit S1StereoImagerAudioProcessorEditor(S1StereoImagerAudioProcessor&);
    ~S1StereoImagerAudioProcessorEditor() override;
    void paint(juce::Graphics&) override;
    void resized() override;

private:
    void timerCallback() override;
    void updateReadouts();

    ClassicS1LookAndFeel classicLAF;
    S1StereoImagerAudioProcessor& processor;

    juce::Slider gainSlider, widthSlider, asymSlider, rotSlider;
    juce::Slider bassSlider, shuffleSlider, freqSlider;
    juce::Label gainReadout, widthReadout, asymReadout, rotReadout;
    juce::Label bassReadout, shuffleReadout, freqReadout;
    juce::Label meterLReadout, meterRReadout;

    juce::TextButton inputModeBtn { "L - R" };
    juce::TextButton meterModeBtn { "L - R" };
    juce::TextButton invLBtn { "+" };
    juce::TextButton swapBtn { "<->" };
    juce::TextButton invRBtn { "+" };

    std::vector<std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment>> attachments;
    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(S1StereoImagerAudioProcessorEditor)
};
