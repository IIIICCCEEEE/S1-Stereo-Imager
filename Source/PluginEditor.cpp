#include "PluginProcessor.h"
#include "PluginEditor.h"

void ClassicS1LookAndFeel::drawLinearSlider(juce::Graphics& g, int x, int y, int width, int height,
                                            float sliderPos, float, float,
                                            const juce::Slider::SliderStyle style, juce::Slider&)
{
    const bool isVertical = (style == juce::Slider::LinearVertical);

    if (isVertical)
    {
        const float cx = x + width * 0.5f;
        g.setColour(juce::Colour(0xff101113));
        g.fillRoundedRectangle(cx - 2.5f, static_cast<float>(y), 5.0f, static_cast<float>(height), 2.0f);

        const float capW = 28.0f;
        const float capH = 26.0f;
        const juce::Rectangle<float> cap(cx - capW * 0.5f, sliderPos - capH * 0.5f, capW, capH);
        juce::ColourGradient grad(juce::Colour(0xff9ea0a2), cap.getX(), cap.getY(),
                                  juce::Colour(0xff4c4e50), cap.getX(), cap.getBottom(), false);
        grad.addColour(0.45, juce::Colour(0xffd0d1d3));
        grad.addColour(0.55, juce::Colour(0xff2c2d2f));
        g.setGradientFill(grad);
        g.fillRoundedRectangle(cap, 2.0f);
        g.setColour(juce::Colour(0xff18191b));
        g.drawRoundedRectangle(cap, 2.0f, 1.2f);
        g.setColour(juce::Colour(0xffe8e9eb));
        g.drawLine(cap.getX() + 2.0f, sliderPos, cap.getRight() - 2.0f, sliderPos, 1.4f);
    }
    else
    {
        const float cy = y + height * 0.5f;
        g.setColour(juce::Colour(0xff101113));
        g.fillRoundedRectangle(static_cast<float>(x), cy - 2.5f, static_cast<float>(width), 5.0f, 2.0f);

        const float capW = 30.0f;
        const float capH = 24.0f;
        const juce::Rectangle<float> cap(sliderPos - capW * 0.5f, cy - capH * 0.5f, capW, capH);
        juce::ColourGradient grad(juce::Colour(0xff6b6d70), cap.getX(), cap.getY(),
                                  juce::Colour(0xff6b6d70), cap.getRight(), cap.getY(), false);
        grad.addColour(0.45, juce::Colour(0xffd4d5d7));
        grad.addColour(0.50, juce::Colour(0xff262729));
        grad.addColour(0.55, juce::Colour(0xffc9cacd));
        g.setGradientFill(grad);
        g.fillRoundedRectangle(cap, 2.0f);
        g.setColour(juce::Colour(0xff18191b));
        g.drawRoundedRectangle(cap, 2.0f, 1.2f);
        g.setColour(juce::Colour(0xffe8e9eb));
        g.drawLine(sliderPos, cap.getY() + 2.0f, sliderPos, cap.getBottom() - 2.0f, 1.4f);
    }
}

void ClassicS1LookAndFeel::drawButtonBackground(juce::Graphics& g, juce::Button& b, const juce::Colour&,
                                                bool, bool isDown)
{
    const auto r = b.getLocalBounds().toFloat().reduced(0.5f);
    const bool toggled = b.getToggleState();
    const juce::Colour top = (isDown || toggled) ? juce::Colour(0xff9c9d9a) : juce::Colour(0xffd5d5d2);
    const juce::Colour bot = (isDown || toggled) ? juce::Colour(0xffb8b9b5) : juce::Colour(0xff9a9b97);
    g.setGradientFill(juce::ColourGradient(top, r.getX(), r.getY(), bot, r.getX(), r.getBottom(), false));
    g.fillRoundedRectangle(r, 2.0f);
    g.setColour(juce::Colour(0xff242524));
    g.drawRoundedRectangle(r, 2.0f, 1.1f);
}

void ClassicS1LookAndFeel::drawButtonText(juce::Graphics& g, juce::TextButton& b, bool, bool)
{
    g.setColour(juce::Colour(0xff161716));
    g.setFont(juce::Font(11.5f, juce::Font::bold));
    g.drawFittedText(b.getButtonText(), b.getLocalBounds(), juce::Justification::centred, 1);
}

S1StereoImagerAudioProcessorEditor::S1StereoImagerAudioProcessorEditor(S1StereoImagerAudioProcessor& p)
: AudioProcessorEditor(&p), processor(p)
{
    setLookAndFeel(&classicLAF);

    auto initSlider = [this](juce::Slider& s, juce::Slider::SliderStyle st, const juce::String& id)
    {
        s.setSliderStyle(st);
        s.setTextBoxStyle(juce::Slider::NoTextBox, false, 0, 0);
        addAndMakeVisible(s);
        attachments.push_back(std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(
            processor.parameters, id, s));
    };

    initSlider(gainSlider, juce::Slider::LinearVertical, "gain");
    initSlider(widthSlider, juce::Slider::LinearVertical, "width");
    initSlider(asymSlider, juce::Slider::LinearHorizontal, "asymmetry");
    initSlider(rotSlider, juce::Slider::LinearHorizontal, "rotation");

    auto initReadout = [this](juce::Label& l)
    {
        l.setJustificationType(juce::Justification::centred);
        l.setFont(juce::Font(11.5f));
        l.setColour(juce::Label::backgroundColourId, juce::Colour(0xffb8b9b6));
        l.setColour(juce::Label::textColourId, juce::Colour(0xff161716));
        l.setColour(juce::Label::outlineColourId, juce::Colour(0xff3e3f3d));
        addAndMakeVisible(l);
    };

    for (auto* lbl : { &gainReadout, &widthReadout, &asymReadout, &rotReadout, &meterLReadout, &meterRReadout })
        initReadout(*lbl);

    for (auto* btn : { &inputModeBtn, &meterModeBtn, &invLBtn, &swapBtn, &invRBtn })
    {
        btn->setClickingTogglesState(true);
        addAndMakeVisible(*btn);
    }

    inputModeBtn.onClick = [this]
    {
        const bool ms = inputModeBtn.getToggleState();
        processor.inputModeMS.store(ms, std::memory_order_relaxed);
        inputModeBtn.setButtonText(ms ? "M - S" : "L - R");
    };
    meterModeBtn.onClick = [this]
    {
        const bool ms = meterModeBtn.getToggleState();
        processor.meterModeMS.store(ms, std::memory_order_relaxed);
        meterModeBtn.setButtonText(ms ? "M - S" : "L - R");
    };
    invLBtn.onClick = [this]
    {
        const bool inv = invLBtn.getToggleState();
        processor.invertL.store(inv, std::memory_order_relaxed);
        invLBtn.setButtonText(inv ? "-" : "+");
    };
    swapBtn.onClick = [this]
    {
        processor.swapLR.store(swapBtn.getToggleState(), std::memory_order_relaxed);
    };
    invRBtn.onClick = [this]
    {
        const bool inv = invRBtn.getToggleState();
        processor.invertR.store(inv, std::memory_order_relaxed);
        invRBtn.setButtonText(inv ? "-" : "+");
    };

    updateReadouts();
    setSize(696, 384);
    startTimerHz(30);
}

S1StereoImagerAudioProcessorEditor::~S1StereoImagerAudioProcessorEditor()
{
    setLookAndFeel(nullptr);
}

void S1StereoImagerAudioProcessorEditor::updateReadouts()
{
    const float gDb = processor.parameters.getRawParameterValue("gain")->load();
    const float wVal = processor.parameters.getRawParameterValue("width")->load();
    const float aDeg = processor.parameters.getRawParameterValue("asymmetry")->load() * 90.0f;
    const float rDeg = processor.parameters.getRawParameterValue("rotation")->load();

    gainReadout.setText(juce::String(gDb, 1), juce::dontSendNotification);
    widthReadout.setText(juce::String(wVal, 2), juce::dontSendNotification);
    asymReadout.setText(juce::String(juce::roundToInt(aDeg)), juce::dontSendNotification);
    rotReadout.setText(juce::String(rDeg, 1), juce::dontSendNotification);

    const float mL = processor.meterLeftDb.load(std::memory_order_relaxed);
    const float mR = processor.meterRightDb.load(std::memory_order_relaxed);
    meterLReadout.setText(mL <= -59.5f ? "-inf" : juce::String(mL, 1), juce::dontSendNotification);
    meterRReadout.setText(mR <= -59.5f ? "-inf" : juce::String(mR, 1), juce::dontSendNotification);
}

void S1StereoImagerAudioProcessorEditor::timerCallback()
{
    updateReadouts();
    repaint();
}

void S1StereoImagerAudioProcessorEditor::paint(juce::Graphics& g)
{
    const auto bounds = getLocalBounds().toFloat();
    juce::ColourGradient panelGrad(juce::Colour(0xffcecfcc), 0.0f, 0.0f,
                                   juce::Colour(0xffb4b5b2), 0.0f, bounds.getHeight(), false);
    g.setGradientFill(panelGrad);
    g.fillRect(bounds);

    // Вертикальные разделители трёх секций
    for (float sx : { 145.0f, 549.0f })
    {
        g.setColour(juce::Colour(0xff232422));
        g.fillRect(sx, 0.0f, 3.0f, bounds.getHeight());
        g.setColour(juce::Colour(0xffe2e3e0));
        g.drawLine(sx + 3.5f, 0.0f, sx + 3.5f, bounds.getHeight(), 1.0f);
    }

    g.setColour(juce::Colour(0xff141514));
    g.drawRect(bounds, 1.5f);

    // Подписи и шкалы левой секции (Gain / Width)
    g.setColour(juce::Colour(0xff161716));
    g.setFont(juce::Font(12.5f));
    g.drawText("Gain", 14, 14, 62, 18, juce::Justification::centred);
    g.drawText("Width", 74, 14, 62, 18, juce::Justification::centred);

    g.setFont(juce::Font(10.5f));
    g.drawText("0", 4, 42, 22, 14, juce::Justification::right);
    g.drawText("-12", 2, 134, 24, 14, juce::Justification::right);
    g.drawText("-24", 2, 226, 24, 14, juce::Justification::right);

    g.drawText("3.0", 62, 42, 24, 14, juce::Justification::right);
    g.drawText("0.0", 62, 226, 24, 14, juce::Justification::right);

    for (int i = 0; i <= 24; ++i)
    {
        const float ty = 48.0f + i * (186.0f / 24.0f);
        const float len = (i % 6 == 0) ? 7.0f : 4.0f;
        g.drawLine(34.0f - len, ty, 34.0f, ty, 1.0f);
        g.drawLine(94.0f - len, ty, 94.0f, ty, 1.0f);
    }

    g.setFont(juce::Font(11.5f));
    g.drawText("Input Mode", 28, 294, 90, 16, juce::Justification::centred);
    g.drawText("L - R", 6, 319, 34, 16, juce::Justification::centred);
    g.drawText("M - S", 104, 319, 36, 16, juce::Justification::centred);

    // Центральный экран стереополя
    const juce::Rectangle<float> screen(161.0f, 16.0f, 372.0f, 214.0f);
    g.setColour(juce::Colour(0xff0b0f14));
    g.fillRoundedRectangle(screen.expanded(3.0f), 2.0f);
    g.setColour(juce::Colour(0xff0b2538));
    g.fillRect(screen);

    g.saveState();
    g.reduceClipRegion(screen.toNearestInt());

    const juce::Point<float> origin(screen.getCentreX(), screen.getBottom() - 24.0f);
    const float maxR = 166.0f;

    g.setColour(juce::Colour(0x443ea4d6));
    for (int ring = 1; ring <= 4; ++ring)
    {
        const float r = maxR * (ring * 0.25f);
        g.drawEllipse(origin.x - r, origin.y - r, r * 2.0f, r * 2.0f, 1.0f);
    }

    // Геометрическая фигура от текущих Width / Asymmetry / Rotation
    const float widthVal = processor.parameters.getRawParameterValue("width")->load();
    const float asymVal = processor.parameters.getRawParameterValue("asymmetry")->load();
    const float rotRad = processor.parameters.getRawParameterValue("rotation")->load()
                         * juce::MathConstants<float>::pi / 180.0f;
    const float spanL = juce::jlimit(0.15f, 1.0f, (widthVal / 3.0f) * (1.0f - asymVal * 0.45f));
    const float spanR = juce::jlimit(0.15f, 1.0f, (widthVal / 3.0f) * (1.0f + asymVal * 0.45f));
    const float topY = origin.y - 84.0f;
    const float tilt = std::sin(rotRad) * 42.0f;

    juce::Path cone;
    cone.startNewSubPath(origin);
    cone.lineTo(origin.x - maxR * spanL, topY - tilt);
    cone.lineTo(origin.x + maxR * spanR, topY + tilt);
    cone.closeSubPath();
    g.setColour(juce::Colour(0x994a4f78));
    g.fillPath(cone);
    g.setColour(juce::Colour(0xffd2d6e0));
    g.strokePath(cone, juce::PathStrokeType(1.6f));
    g.drawLine(origin.x, origin.y, origin.x + std::sin(rotRad) * 165.0f, screen.getY() + 14.0f, 1.5f);

    // Живая трасса гониометра поверх сетки
    const int writePos = processor.scopeWritePos.load(std::memory_order_relaxed);
    juce::Path trace;
    for (int i = 0; i < S1StereoImagerAudioProcessor::scopeSize; i += 2)
    {
        const int idx = (writePos + i) % S1StereoImagerAudioProcessor::scopeSize;
        const float ls = processor.scopeL[static_cast<size_t>(idx)];
        const float rs = processor.scopeR[static_cast<size_t>(idx)];
        const float sx = juce::jlimit(-1.0f, 1.0f, (ls - rs) * 0.7071f);
        const float sy = juce::jlimit(0.0f, 1.0f, std::abs(ls + rs) * 0.7071f);
        const float px = origin.x + sx * (maxR * 0.95f);
        const float py = origin.y - sy * (maxR * 0.95f);
        if (i == 0)
            trace.startNewSubPath(px, py);
        else
            trace.lineTo(px, py);
    }
    g.setColour(juce::Colour(0xaa7fd8ff));
    g.strokePath(trace, juce::PathStrokeType(1.2f));
    g.restoreState();

    // Нижняя шкала дБ экрана
    const char* dbLabels[] = { "0", "-6", "-12", "-18", "-24", "-18", "-12", "-6", "0" };
    g.setColour(juce::Colour(0xffdbe2e8));
    g.setFont(juce::Font(11.0f));
    for (int i = 0; i < 9; ++i)
    {
        const float lx = screen.getX() + 8.0f + i * ((screen.getWidth() - 16.0f) / 8.0f);
        g.drawText(dbLabels[i], static_cast<int>(lx) - 16, static_cast<int>(screen.getBottom()) - 18,
                   32, 14, juce::Justification::centred);
    }

    // Подписи и деления Asymmetry / Rotation
    g.setColour(juce::Colour(0xff161716));
    g.setFont(juce::Font(12.5f));
    g.drawText("Asymmetry", 156, 266, 86, 20, juce::Justification::left);
    g.drawText("Rotation", 156, 326, 86, 20, juce::Justification::left);

    for (int i = 0; i <= 24; ++i)
    {
        const float tx = 248.0f + i * (202.0f / 24.0f);
        const float h = (i % 12 == 0) ? 8.0f : 4.5f;
        g.drawLine(tx, 286.0f, tx, 286.0f + h, 1.0f);
        g.drawLine(tx, 346.0f, tx, 346.0f + h, 1.0f);
    }
    g.setFont(juce::Font(10.5f));
    g.drawText("-90", 236, 295, 26, 14, juce::Justification::centred);
    g.drawText("0", 336, 295, 26, 14, juce::Justification::centred);
    g.drawText("90", 436, 295, 26, 14, juce::Justification::centred);
    g.drawText("-45", 236, 355, 26, 14, juce::Justification::centred);
    g.drawText("0", 336, 355, 26, 14, juce::Justification::centred);
    g.drawText("45", 436, 355, 26, 14, juce::Justification::centred);

    // Правая секция: Output-индикаторы и Meter Mode
    g.setFont(juce::Font(12.5f));
    g.drawText("Output", 560, 14, 126, 18, juce::Justification::centred);

    auto drawMeterBar = [&g](juce::Rectangle<float> bar, float db)
    {
        g.setColour(juce::Colour(0xff141517));
        g.fillRoundedRectangle(bar, 2.0f);
        const float norm = juce::jlimit(0.0f, 1.0f, (db + 30.0f) / 30.0f);
        const float fillH = (bar.getHeight() - 4.0f) * norm;
        if (fillH > 0.5f)
        {
            juce::Rectangle<float> active(bar.getX() + 2.0f, bar.getBottom() - 2.0f - fillH,
                                          bar.getWidth() - 4.0f, fillH);
            juce::ColourGradient mg(juce::Colour(0xffffb336), active.getX(), active.getY(),
                                    juce::Colour(0xffe06f00), active.getX(), active.getBottom(), false);
            g.setGradientFill(mg);
            g.fillRect(active);
        }
    };

    drawMeterBar({ 578.0f, 44.0f, 18.0f, 202.0f }, processor.meterLeftDb.load(std::memory_order_relaxed));
    drawMeterBar({ 648.0f, 44.0f, 18.0f, 202.0f }, processor.meterRightDb.load(std::memory_order_relaxed));

    const char* mLabels[] = { "0", "-6", "-12", "-18", "-24", "-30" };
    g.setFont(juce::Font(10.5f));
    for (int i = 0; i < 6; ++i)
    {
        const float my = 46.0f + i * (194.0f / 5.0f);
        g.drawText(mLabels[i], 606, static_cast<int>(my) - 7, 32, 14, juce::Justification::centred);
    }

    g.setFont(juce::Font(11.5f));
    g.drawText("Meter Mode", 574, 294, 98, 16, juce::Justification::centred);
    g.drawText("L - R", 554, 319, 38, 16, juce::Justification::centred);
    g.drawText("M - S", 654, 319, 38, 16, juce::Justification::centred);
}

void S1StereoImagerAudioProcessorEditor::resized()
{
    gainSlider.setBounds(28, 36, 36, 212);
    widthSlider.setBounds(88, 36, 36, 212);
    gainReadout.setBounds(24, 260, 42, 20);
    widthReadout.setBounds(84, 260, 42, 20);

    inputModeBtn.setBounds(44, 316, 56, 22);
    invLBtn.setBounds(26, 350, 22, 20);
    swapBtn.setBounds(50, 350, 44, 20);
    invRBtn.setBounds(96, 350, 22, 20);

    asymSlider.setBounds(234, 258, 228, 30);
    rotSlider.setBounds(234, 318, 228, 30);
    asymReadout.setBounds(472, 264, 42, 20);
    rotReadout.setBounds(472, 324, 42, 20);

    meterLReadout.setBounds(564, 260, 46, 20);
    meterRReadout.setBounds(634, 260, 46, 20);
    meterModeBtn.setBounds(594, 316, 56, 22);
}


