#include "PluginProcessor.h"
#include "PluginEditor.h"

juce::AudioProcessorValueTreeState::ParameterLayout AmpSimProcessor::createLayout()
{
    using Param = juce::AudioParameterFloat;
    using Range = juce::NormalisableRange<float>;

    juce::AudioProcessorValueTreeState::ParameterLayout layout;
    layout.add(std::make_unique<Param>("input_vol", "Input Vol", Range{0.f,2.f,0.01f}, 1.00f));
    layout.add(std::make_unique<Param>("gain",     "Gain",     Range{0.f,1.f,0.01f}, 0.85f));
    layout.add(std::make_unique<Param>("bass",     "Bass",     Range{0.f,1.f,0.01f}, 0.55f));
    layout.add(std::make_unique<Param>("mid",      "Mid",      Range{0.f,1.f,0.01f}, 0.30f));
    layout.add(std::make_unique<Param>("treble",   "Treble",   Range{0.f,1.f,0.01f}, 0.65f));
    layout.add(std::make_unique<Param>("presence", "Presence", Range{0.f,1.f,0.01f}, 0.75f));
    layout.add(std::make_unique<Param>("volume",   "Volume",   Range{0.f,1.f,0.01f}, 0.80f));
    return layout;
}

AmpSimProcessor::AmpSimProcessor()
    : AudioProcessor(BusesProperties()
                         .withInput ("Input",  juce::AudioChannelSet::mono(), true)
                         .withOutput("Output", juce::AudioChannelSet::stereo(), true)),
      apvts(*this, nullptr, "AmpSimState", createLayout())
{
    dsp_.init(44100);  // default; real rate set in prepareToPlay
    dsp_.buildUserInterface(&paramMap_);
}

void AmpSimProcessor::prepareToPlay(double sampleRate, int samplesPerBlock)
{
    dsp_.init(static_cast<int>(sampleRate));
    monoBuf_.resize(static_cast<size_t>(samplesPerBlock));
}

void AmpSimProcessor::processBlock(juce::AudioBuffer<float>& buffer,
                                   juce::MidiBuffer&)
{
    juce::ScopedNoDenormals noDenormals;

    // Push APVTS values into Faust zones (atomic reads are audio-thread safe)
    if (paramMap_.gain)     *paramMap_.gain     = apvts.getRawParameterValue("gain")->load();
    if (paramMap_.bass)     *paramMap_.bass     = apvts.getRawParameterValue("bass")->load();
    if (paramMap_.mid)      *paramMap_.mid      = apvts.getRawParameterValue("mid")->load();
    if (paramMap_.treble)   *paramMap_.treble   = apvts.getRawParameterValue("treble")->load();
    if (paramMap_.presence) *paramMap_.presence = apvts.getRawParameterValue("presence")->load();
    if (paramMap_.volume)   *paramMap_.volume   = apvts.getRawParameterValue("volume")->load();

    const int numSamples = buffer.getNumSamples();
    const float inputGain = apvts.getRawParameterValue("input_vol")->load();

    // Faust DSP is mono-in / mono-out; mix down input to channel 0
    for (int ch = 1; ch < buffer.getNumChannels(); ++ch)
        buffer.addFrom(0, 0, buffer, ch, 0, numSamples, 0.5f);

    // Apply input gain
    buffer.applyGain(0, 0, numSamples, inputGain);

    float* inputs[1]  = { buffer.getWritePointer(0) };
    float* outputs[1] = { monoBuf_.data() };
    dsp_.compute(numSamples, inputs, outputs);

    // Spread mono result to all output channels
    buffer.copyFrom(0, 0, monoBuf_.data(), numSamples);
    for (int ch = 1; ch < buffer.getNumChannels(); ++ch)
        buffer.copyFrom(ch, 0, monoBuf_.data(), numSamples);
}

juce::AudioProcessorEditor* AmpSimProcessor::createEditor()
{
    return new AmpSimEditor(*this);
}

void AmpSimProcessor::getStateInformation(juce::MemoryBlock& dest)
{
    auto state = apvts.copyState();
    std::unique_ptr<juce::XmlElement> xml(state.createXml());
    copyXmlToBinary(*xml, dest);
}

void AmpSimProcessor::setStateInformation(const void* data, int size)
{
    std::unique_ptr<juce::XmlElement> xml(getXmlFromBinary(data, size));
    if (xml && xml->hasTagName(apvts.state.getType()))
        apvts.replaceState(juce::ValueTree::fromXml(*xml));
}

juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter()
{
    return new AmpSimProcessor();
}
