#pragma once

#include <JuceHeader.h>

// Faust base classes (LGPL, bundled under cpp/faust/)
#include "faust/export.h"
#include "faust/gui/meta.h"
#include "faust/gui/UI.h"
#include "faust/dsp/dsp.h"
// Faust-generated signal chain
#include "generated/ampsim.hpp"

// Minimal UI implementation: captures zone pointers from buildUserInterface()
class ParamMap : public UI
{
public:
    // Called once after ampsim::init() to wire up all slider zones
    struct Zone { FAUSTFLOAT* ptr; };

    FAUSTFLOAT* gain     = nullptr;
    FAUSTFLOAT* bass     = nullptr;
    FAUSTFLOAT* mid      = nullptr;
    FAUSTFLOAT* treble   = nullptr;
    FAUSTFLOAT* presence = nullptr;
    FAUSTFLOAT* volume   = nullptr;

    // UIReal<float> pure-virtual overrides
    void openTabBox(const char*) override {}
    void openHorizontalBox(const char*) override {}
    void openVerticalBox(const char*) override {}
    void closeBox() override {}
    void addButton(const char*, FAUSTFLOAT*) override {}
    void addCheckButton(const char*, FAUSTFLOAT*) override {}
    void addNumEntry(const char*, FAUSTFLOAT*, FAUSTFLOAT, FAUSTFLOAT, FAUSTFLOAT, FAUSTFLOAT) override {}
    void addHorizontalBargraph(const char*, FAUSTFLOAT*, FAUSTFLOAT, FAUSTFLOAT) override {}
    void addVerticalBargraph(const char*, FAUSTFLOAT*, FAUSTFLOAT, FAUSTFLOAT) override {}
    void addSoundfile(const char*, const char*, Soundfile**) override {}
    void declare(FAUSTFLOAT*, const char*, const char*) override {}

    void addVerticalSlider(const char* l, FAUSTFLOAT* z,
                           FAUSTFLOAT, FAUSTFLOAT, FAUSTFLOAT, FAUSTFLOAT) override
    {
        mapSlot(l, z);
    }
    void addHorizontalSlider(const char* l, FAUSTFLOAT* z,
                             FAUSTFLOAT, FAUSTFLOAT, FAUSTFLOAT, FAUSTFLOAT) override
    {
        mapSlot(l, z);
    }

private:
    void mapSlot(const char* label, FAUSTFLOAT* z)
    {
        juce::String s(label);
        if      (s == "gain")     gain     = z;
        else if (s == "bass")     bass     = z;
        else if (s == "mid")      mid      = z;
        else if (s == "treble")   treble   = z;
        else if (s == "presence") presence = z;
        else if (s == "volume")   volume   = z;
    }
};

// -----------------------------------------------------------------------

class AmpSimProcessor : public juce::AudioProcessor
{
public:
    AmpSimProcessor();
    ~AmpSimProcessor() override = default;

    // AudioProcessor
    void prepareToPlay(double sampleRate, int samplesPerBlock) override;
    void releaseResources() override {}
    void processBlock(juce::AudioBuffer<float>&, juce::MidiBuffer&) override;
    void processBlock(juce::AudioBuffer<double>&, juce::MidiBuffer&) override {}
    bool supportsDoublePrecisionProcessing() const override { return false; }

    juce::AudioProcessorEditor* createEditor() override;
    bool hasEditor() const override { return true; }

    const juce::String getName() const override { return "AmpSim"; }
    bool acceptsMidi() const override { return false; }
    bool producesMidi() const override { return false; }
    double getTailLengthSeconds() const override { return 0.0; }

    int getNumPrograms() override { return 1; }
    int getCurrentProgram() override { return 0; }
    void setCurrentProgram(int) override {}
    const juce::String getProgramName(int) override { return {}; }
    void changeProgramName(int, const juce::String&) override {}

    void getStateInformation(juce::MemoryBlock& dest) override;
    void setStateInformation(const void* data, int size) override;

    juce::AudioProcessorValueTreeState apvts;

private:
    ampsim dsp_;
    ParamMap paramMap_;
    std::vector<float> monoBuf_;  // output staging buffer

    static juce::AudioProcessorValueTreeState::ParameterLayout createLayout();

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(AmpSimProcessor)
};
