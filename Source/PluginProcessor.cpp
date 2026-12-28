#include "PluginProcessor.h"
#include "PluginEditor.h"

S1StereoImagerAudioProcessor::S1StereoImagerAudioProcessor()
: AudioProcessor(BusesProperties().withInput("Input", juce::AudioChannelSet::stereo(), true)
                                  .withOutput("Output", juce::AudioChannelSet::stereo(), true)),
  parameters(*this, nullptr, "PARAMETERS", createParameterLayout()) {}

juce::AudioProcessorValueTreeState::ParameterLayout S1StereoImagerAudioProcessor::createParameterLayout()
{
    using P = juce::AudioProcessorValueTreeState;
    std::vector<std::unique_ptr<juce::RangedAudioParameter>> p;
    p.push_back(std::make_unique<juce::AudioParameterFloat>("gain", "Gain", -24.0f, 12.0f, 0.0f));
    p.push_back(std::make_unique<juce::AudioParameterFloat>("width", "Width", 0.0f, 2.0f, 1.0f));
    p.push_back(std::make_unique<juce::AudioParameterFloat>("rotation", "Rotation", -180.0f, 180.0f, 0.0f));
    p.push_back(std::make_unique<juce::AudioParameterFloat>("asymmetry", "Asymmetry", -1.0f, 1.0f, 0.0f));
    p.push_back(std::make_unique<juce::AudioParameterFloat>("bass", "Bass Trim", -12.0f, 12.0f, 0.0f));
    p.push_back(std::make_unique<juce::AudioParameterFloat>("shuffle", "Shuffle", 0.0f, 2.0f, 1.0f));
    p.push_back(std::make_unique<juce::AudioParameterFloat>("freq", "Shuffle Freq", juce::NormalisableRange<float>(40.0f, 800.0f, 1.0f, 0.35f), 250.0f));
    return { p.begin(), p.end() };
}

void S1StereoImagerAudioProcessor::prepareToPlay(double sr, int)
{
    juce::dsp::ProcessSpec spec{ sr, 512, 1 };
    lowPassL.reset(); lowPassR.reset();
    lowPassL.prepare(spec); lowPassR.prepare(spec);
    const auto f = parameters.getRawParameterValue("freq")->load();
    lowPassL.setCutoffFrequency(f); lowPassR.setCutoffFrequency(f);
}

void S1StereoImagerAudioProcessor::processBlock(juce::AudioBuffer<float>& buffer, juce::MidiBuffer&)
{
    juce::ScopedNoDenormals noDenormals;
    const int n = buffer.getNumSamples();
    if (buffer.getNumChannels() < 2) return;

    const float gain = juce::Decibels::decibelsToGain(parameters.getRawParameterValue("gain")->load());
    const float width = parameters.getRawParameterValue("width")->load();
    const float rotation = parameters.getRawParameterValue("rotation")->load() * juce::MathConstants<float>::pi / 180.0f;
    const float asym = parameters.getRawParameterValue("asymmetry")->load();
    const float bass = juce::Decibels::decibelsToGain(parameters.getRawParameterValue("bass")->load());
    const float shuffle = parameters.getRawParameterValue("shuffle")->load();
    const float freq = parameters.getRawParameterValue("freq")->load();
    lowPassL.setCutoffFrequency(freq); lowPassR.setCutoffFrequency(freq);

    auto* l = buffer.getWritePointer(0);
    auto* r = buffer.getWritePointer(1);
    const float c = std::cos(rotation), s = std::sin(rotation);

    for (int i = 0; i < n; ++i)
    {
        const float inL = l[i], inR = r[i];
        float mid = 0.5f * (inL + inR);
        float side = 0.5f * (inL - inR);

        // Frequency-dependent low-band side adjustment ("shuffle" style control).
        const float lowL = lowPassL.processSample(0, inL);
        const float lowR = lowPassR.processSample(0, inR);
        const float lowMid = 0.5f * (lowL + lowR);
        const float lowSide = 0.5f * (lowL - lowR);
        const float highMid = mid - lowMid;
        const float highSide = side - lowSide;

        const float lowSideAdjusted = lowSide * shuffle;
        const float lowMidAdjusted = lowMid * bass;
        mid = lowMidAdjusted + highMid;
        side = lowSideAdjusted + highSide * width;

        float outL = mid + side * (1.0f + asym);
        float outR = mid - side * (1.0f - asym);

        // Stereo image rotation in the L/R plane.
        const float rotL = c * outL - s * outR;
        const float rotR = s * outL + c * outR;
        l[i] = rotL * gain;
        r[i] = rotR * gain;

        const float outFinalL = l[i];
        const float outFinalR = r[i];
        const int idx = scopeWritePos.load(std::memory_order_relaxed);
        scopeL[static_cast<size_t>(idx)] = outFinalL;
        scopeR[static_cast<size_t>(idx)] = outFinalR;
        scopeWritePos.store((idx + 1) % scopeSize, std::memory_order_relaxed);

        const float corrAlpha = 0.002f;
        const float denom = std::sqrt((outFinalL * outFinalL + 1e-9f) * (outFinalR * outFinalR + 1e-9f));
        const float instCorr = juce::jlimit(-1.0f, 1.0f, (outFinalL * outFinalR) / denom);
        const float prevCorr = correlation.load(std::memory_order_relaxed);
        correlation.store(prevCorr + corrAlpha * (instCorr - prevCorr), std::memory_order_relaxed);
    }
}

juce::AudioProcessorEditor* S1StereoImagerAudioProcessor::createEditor()
{ return new S1StereoImagerAudioProcessorEditor(*this); }

void S1StereoImagerAudioProcessor::getStateInformation(juce::MemoryBlock& dest)
{
    auto state = parameters.copyState();
    std::unique_ptr<juce::XmlElement> xml(state.createXml());
    copyXmlToBinary(*xml, dest);
}
void S1StereoImagerAudioProcessor::setStateInformation(const void* data, int size)
{
    std::unique_ptr<juce::XmlElement> xml(getXmlFromBinary(data, size));
    if (xml && xml->hasTagName(parameters.state.getType()))
        parameters.replaceState(juce::ValueTree::fromXml(*xml));
}

juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter()
{ return new S1StereoImagerAudioProcessor(); }
