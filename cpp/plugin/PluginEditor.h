#pragma once

#include <JuceHeader.h>
#include "PluginProcessor.h"

class AmpSimEditor : public juce::AudioProcessorEditor
{
public:
    explicit AmpSimEditor(AmpSimProcessor&);
    ~AmpSimEditor() override = default;

    void paint(juce::Graphics&) override;
    void resized() override;

private:
    AmpSimProcessor& proc_;

    struct KnobSet
    {
        juce::Slider knob;
        juce::Label  label;
        std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> attachment;
    };

    std::array<KnobSet, 6> knobs_;

    static constexpr std::array<const char*, 6> kParamIds  = {"gain","bass","mid","treble","presence","volume"};
    static constexpr std::array<const char*, 6> kParamLabels = {"GAIN","BASS","MID","TREBLE","PRESENCE","VOLUME"};

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(AmpSimEditor)
};
