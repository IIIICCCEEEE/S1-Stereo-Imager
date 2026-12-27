#include "PluginEditor.h"

S1StereoImagerAudioProcessorEditor::S1StereoImagerAudioProcessorEditor(S1StereoImagerAudioProcessor& p)
: AudioProcessorEditor(&p), processor(p)
{
    setSize(650, 390);
    title.setText("S1  STEREO IMAGER", juce::dontSendNotification);
    title.setJustificationType(juce::Justification::centred);
    title.setFont(juce::Font(juce::FontOptions(25.0f, juce::Font::bold)));
    title.setColour(juce::Label::textColourId, juce::Colour(0xffe7edf5));
    addAndMakeVisible(title);

    setupSlider(gain, "gain", "GAIN");
    setupSlider(width, "width", "WIDTH");
    setupSlider(rotation, "rotation", "ROTATION");
    setupSlider(asymmetry, "asymmetry", "ASYMMETRY");
    setupSlider(bass, "bass", "BASS TRIM");
    setupSlider(shuffle, "shuffle", "SHUFFLE");
    setupSlider(freq, "freq", "FREQ");
}
void S1StereoImagerAudioProcessorEditor::setupSlider(Slider& s, const juce::String& id, const juce::String& caption)
{
    s.setSliderStyle(Slider::RotaryHorizontalVerticalDrag);
    s.setTextBoxStyle(Slider::TextBoxBelow, false, 72, 20);
    s.setColour(Slider::rotarySliderFillColourId, juce::Colour(0xff48b8d0));
    s.setColour(Slider::thumbColourId, juce::Colour(0xfff0f4f8));
    s.setColour(Slider::textBoxTextColourId, juce::Colours::white);
    s.setColour(Slider::textBoxOutlineColourId, juce::Colour(0xff344454));
    addAndMakeVisible(s);
    auto label = std::make_unique<juce::Label>();
    label->setText(caption, juce::dontSendNotification);
    label->setJustificationType(juce::Justification::centred);
    label->setColour(juce::Label::textColourId, juce::Colour(0xffb7c5d2));
    addAndMakeVisible(*label);
    labels.push_back(std::move(label));
    attachments.push_back(std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(processor.parameters, id, s));
}
void S1StereoImagerAudioProcessorEditor::paint(juce::Graphics& g)
{
    g.fillAll(juce::Colour(0xff101923));
    g.setColour(juce::Colour(0xff263746));
    g.drawRoundedRectangle(getLocalBounds().toFloat().reduced(8.0f), 12.0f, 1.5f);
    g.setColour(juce::Colour(0xff48b8d0));
    g.drawLine(24.0f, 58.0f, 626.0f, 58.0f, 1.0f);
    g.setColour(juce::Colour(0xff8395a5));
    g.setFont(12.0f);
    g.drawFittedText("STEREO FIELD PROCESSOR  •  VST3", 0, 355, 650, 20, juce::Justification::centred, 1);
}
void S1StereoImagerAudioProcessorEditor::resized()
{
    title.setBounds(20, 12, 610, 42);
    const int x0 = 22, y0 = 72, w = 150, h = 125, gap = 12;
    Slider* sliders[] = { &gain, &width, &rotation, &asymmetry, &bass, &shuffle, &freq };
    for (int i = 0; i < 7; ++i)
    {
        const int row = i / 4, col = i % 4;
        const int x = x0 + col * (w + gap);
        const int y = y0 + row * 135;
        labels[(size_t)i]->setBounds(x, y, w, 22);
        sliders[i]->setBounds(x + 8, y + 22, w - 16, h - 22);
    }
}
