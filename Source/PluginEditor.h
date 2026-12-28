#pragma once
#include "PluginProcessor.h"

class S1StereoImagerAudioProcessorEditor : public juce::AudioProcessorEditor,
                                           private juce::Timer
{
public:
    explicit S1StereoImagerAudioProcessorEditor(S1StereoImagerAudioProcessor&);
    void paint(juce::Graphics&) override;
    void resized() override;
private:
    void timerCallback() override;
    using Slider = juce::Slider;
    S1StereoImagerAudioProcessor& processor;
    Slider gain, width, rotation, asymmetry, bass, shuffle, freq;
    juce::Label title;
    std::vector<std::unique_ptr<juce::Label>> labels;
    std::vector<std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment>> attachments;
    void setupSlider(Slider&, const juce::String&, const juce::String&);
    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(S1StereoImagerAudioProcessorEditor)
};
