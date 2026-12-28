#include "PluginProcessor.h"
#include "PluginEditor.h"

S1StereoImagerAudioProcessorEditor::S1StereoImagerAudioProcessorEditor(S1StereoImagerAudioProcessor& p)
: AudioProcessorEditor(&p), processor(p)
{
    title.setText("S1 STEREO IMAGER", juce::dontSendNotification);
    title.setJustificationType(juce::Justification::centred);
    title.setFont(juce::Font(25.0f, juce::Font::bold));
    title.setColour(juce::Label::textColourId, juce::Colour(0xffe7edf5));
    addAndMakeVisible(title);

    setupSlider(gain, "gain", "GAIN");
    setupSlider(width, "width", "WIDTH");
    setupSlider(rotation, "rotation", "ROTATION");
    setupSlider(asymmetry, "asymmetry", "ASYMMETRY");
    setupSlider(bass, "bass", "BASS TRIM");
    setupSlider(shuffle, "shuffle", "SHUFFLE");
    setupSlider(freq, "freq", "FREQ");

    setSize(650, 520);
    startTimerHz(30);
}

void S1StereoImagerAudioProcessorEditor::setupSlider(Slider& s, const juce::String& id, const juce::String& caption)
{
    s.setSliderStyle(Slider::RotaryHorizontalVerticalDrag);
    s.setTextBoxStyle(Slider::TextBoxBelow, false, 72, 20);
    s.setColour(Slider::rotarySliderFillColourId, juce::Colour(0xff4480d0));
    s.setColour(Slider::thumbColourId, juce::Colour(0xffff8f4f));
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

void S1StereoImagerAudioProcessorEditor::timerCallback()
{
    repaint(20, 365, getWidth() - 40, 140);
}

void S1StereoImagerAudioProcessorEditor::paint(juce::Graphics& g)
{
    g.fillAll(juce::Colour(0xff181923));
    g.setColour(juce::Colour(0xff263746));
    g.drawRoundedRectangle(getLocalBounds().toFloat().reduced(10.0f), 10.0f, 1.5f);

    // Панель гониометра (слева)
    const juce::Rectangle<float> scopeArea(24.0f, 372.0f, 128.0f, 128.0f);
    g.setColour(juce::Colour(0xff11131c));
    g.fillRoundedRectangle(scopeArea, 8.0f);
    g.setColour(juce::Colour(0xff263746));
    g.drawRoundedRectangle(scopeArea, 8.0f, 1.2f);

    const auto centre = scopeArea.getCentre();
    const float radius = scopeArea.getWidth() * 0.44f;

    g.setColour(juce::Colour(0x33b7c5d2));
    g.drawLine(centre.x, scopeArea.getY() + 8.0f, centre.x, scopeArea.getBottom() - 8.0f, 1.0f);
    g.drawLine(scopeArea.getX() + 8.0f, centre.y, scopeArea.getRight() - 8.0f, centre.y, 1.0f);

    const int writePos = processor.scopeWritePos.load(std::memory_order_relaxed);
    juce::Path trace;
    constexpr int step = 2;
    for (int i = 0; i < S1StereoImagerAudioProcessor::scopeSize; i += step)
    {
        const int idx = (writePos + i) % S1StereoImagerAudioProcessor::scopeSize;
        const float lSample = processor.scopeL[static_cast<size_t>(idx)];
        const float rSample = processor.scopeR[static_cast<size_t>(idx)];
        const float sx = juce::jlimit(-1.0f, 1.0f, (lSample - rSample) * 0.7071f);
        const float sy = juce::jlimit(-1.0f, 1.0f, (lSample + rSample) * 0.7071f);
        const float px = centre.x + sx * radius;
        const float py = centre.y - sy * radius;
        if (i == 0)
            trace.startNewSubPath(px, py);
        else
            trace.lineTo(px, py);
    }
    g.setColour(juce::Colour(0xcc4480d0));
    g.strokePath(trace, juce::PathStrokeType(1.3f));

    // Панель коррелометра фазы (справа)
    const juce::Rectangle<float> corrCard(168.0f, 396.0f, 458.0f, 80.0f);
    g.setColour(juce::Colour(0xff11131c));
    g.fillRoundedRectangle(corrCard, 8.0f);
    g.setColour(juce::Colour(0xff263746));
    g.drawRoundedRectangle(corrCard, 8.0f, 1.2f);

    const float corr = juce::jlimit(-1.0f, 1.0f, processor.correlation.load(std::memory_order_relaxed));
    g.setColour(juce::Colour(0xffb7c5d2));
    g.setFont(juce::Font(13.0f, juce::Font::bold));
    g.drawText("PHASE CORRELATION: " + juce::String(corr, 2),
               184, 404, 300, 20, juce::Justification::left);

    const juce::Rectangle<float> bar(184.0f, 434.0f, 426.0f, 14.0f);
    g.setColour(juce::Colour(0xff1f2433));
    g.fillRoundedRectangle(bar, 5.0f);

    const float barMid = bar.getCentreX();
    const float fillW = std::abs(corr) * (bar.getWidth() * 0.5f);
    const float fillX = (corr >= 0.0f) ? barMid : (barMid - fillW);
    g.setColour(corr >= 0.0f ? juce::Colour(0xff4480d0) : juce::Colour(0xffff8f4f));
    g.fillRoundedRectangle(fillX, bar.getY(), fillW, bar.getHeight(), 4.0f);

    g.setColour(juce::Colour(0x88e7edf5));
    g.drawLine(barMid, bar.getY() - 3.0f, barMid, bar.getBottom() + 3.0f, 1.2f);

    g.setFont(juce::Font(11.0f));
    g.setColour(juce::Colour(0xffb7c5d2));
    g.drawText("-1", 184, 452, 30, 16, juce::Justification::left);
    g.drawText("0", static_cast<int>(barMid) - 15, 452, 30, 16, juce::Justification::centred);
    g.drawText("+1", 580, 452, 30, 16, juce::Justification::right);
}

void S1StereoImagerAudioProcessorEditor::resized()
{
    title.setBounds(20, 18, getWidth() - 40, 34);

    Slider* sliders[] = { &gain, &width, &rotation, &asymmetry, &bass, &shuffle, &freq };
    constexpr int cols = 4;
    constexpr int cellW = 148;
    constexpr int cellH = 142;
    constexpr int startX = 28;
    constexpr int startY = 72;

    for (int i = 0; i < 7; ++i)
    {
        const int col = i % cols;
        const int row = i / cols;
        const int x = startX + col * cellW;
        const int y = startY + row * cellH;
        if (i < static_cast<int>(labels.size()))
            labels[static_cast<size_t>(i)]->setBounds(x, y, cellW - 8, 20);
        sliders[i]->setBounds(x + 14, y + 20, cellW - 36, 112);
    }
}

