#include "PluginProcessor.h"
#include "PluginEditor.h"

juce::AudioProcessorValueTreeState::ParameterLayout AmpSimProcessor::createLayout()
{
    using Param  = juce::AudioParameterFloat;
    using Choice = juce::AudioParameterChoice;
    using Range  = juce::NormalisableRange<float>;

    juce::AudioProcessorValueTreeState::ParameterLayout layout;
    layout.add(std::make_unique<Param>  ("input_vol",      "Input Vol",     Range{0.f,2.f,0.01f}, 1.00f));
    layout.add(std::make_unique<Param>  ("gain",           "Gain",          Range{0.f,1.f,0.01f}, 0.80f));
    layout.add(std::make_unique<Param>  ("bass",           "Bass",          Range{0.f,1.f,0.01f}, 0.50f));
    layout.add(std::make_unique<Param>  ("mid",            "Mid",           Range{0.f,1.f,0.01f}, 0.40f));
    layout.add(std::make_unique<Param>  ("treble",         "Treble",        Range{0.f,1.f,0.01f}, 0.60f));
    layout.add(std::make_unique<Param>  ("presence",       "Presence",      Range{0.f,1.f,0.01f}, 0.50f));
    layout.add(std::make_unique<Param>  ("volume",         "Volume",        Range{0.f,1.f,0.01f}, 0.80f));
    layout.add(std::make_unique<Choice> ("preamp_model",   "Preamp Model",
        juce::StringArray{"5150","JCM800","Rectifier","Fender"}, 0));
    layout.add(std::make_unique<Choice> ("tonestack_model","Tonestack",
        juce::StringArray{"5150","Marshall","Fender"}, 0));
    layout.add(std::make_unique<Choice> ("channel",        "Channel",
        juce::StringArray{"Lead","Clean"}, 0));
    return layout;
}

AmpSimProcessor::AmpSimProcessor()
    : AudioProcessor(BusesProperties()
          .withInput ("Input",  juce::AudioChannelSet::mono(),   true)
          .withOutput("Output", juce::AudioChannelSet::stereo(), true)),
      apvts(*this, nullptr, "AmpSimState", createLayout())
{}

void AmpSimProcessor::prepareToPlay(double sampleRate, int samplesPerBlock)
{
    chain_.prepare(sampleRate, samplesPerBlock);
    setLatencySamples(chain_.getCabinetLatency());
    monoBuf_.resize(static_cast<size_t>(samplesPerBlock));
}

AmpParams AmpSimProcessor::readParams() const
{
    auto get = [&](const char* id) {
        return apvts.getRawParameterValue(id)->load();
    };
    AmpParams p;
    p.inputVol  = get("input_vol");
    p.gain      = get("gain");
    p.bass      = get("bass");
    p.mid       = get("mid");
    p.treble    = get("treble");
    p.presence  = get("presence");
    p.volume    = get("volume");
    p.preampIdx = static_cast<int>(get("preamp_model"));
    p.tsIdx     = static_cast<int>(get("tonestack_model"));
    p.channel   = static_cast<int>(get("channel"));
    return p;
}

void AmpSimProcessor::processBlock(juce::AudioBuffer<float>& buffer,
                                   juce::MidiBuffer&)
{
    juce::ScopedNoDenormals noDenormals;

    const int numSamples = buffer.getNumSamples();

    // Mix all input channels to mono in channel 0
    for (int ch = 1; ch < buffer.getNumChannels(); ++ch)
        buffer.addFrom(0, 0, buffer, ch, 0, numSamples, 0.5f);

    // Copy mono input to working buffer
    monoBuf_.resize(static_cast<size_t>(numSamples));
    juce::FloatVectorOperations::copy(monoBuf_.data(),
                                      buffer.getReadPointer(0), numSamples);

    chain_.process(monoBuf_.data(), numSamples, readParams());

    // Spread mono result to all output channels
    for (int ch = 0; ch < buffer.getNumChannels(); ++ch)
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
