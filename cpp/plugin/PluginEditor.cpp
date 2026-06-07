#include "PluginEditor.h"

AmpSimEditor::AmpSimEditor(AmpSimProcessor& p)
    : AudioProcessorEditor(&p), proc_(p)
{
    setSize(540, 200);

    for (int i = 0; i < 6; ++i)
    {
        auto& ks = knobs_[i];

        ks.knob.setSliderStyle(juce::Slider::RotaryVerticalDrag);
        ks.knob.setTextBoxStyle(juce::Slider::TextBoxBelow, false, 60, 18);
        ks.knob.setColour(juce::Slider::rotarySliderFillColourId,   juce::Colour(0xFFE8A020));
        ks.knob.setColour(juce::Slider::rotarySliderOutlineColourId, juce::Colour(0xFF444444));
        ks.knob.setColour(juce::Slider::thumbColourId,               juce::Colours::white);
        ks.knob.setColour(juce::Slider::textBoxTextColourId,         juce::Colours::lightgrey);
        ks.knob.setColour(juce::Slider::textBoxBackgroundColourId,   juce::Colour(0xFF222222));
        ks.knob.setColour(juce::Slider::textBoxOutlineColourId,      juce::Colours::transparentBlack);
        addAndMakeVisible(ks.knob);

        ks.label.setText(kParamLabels[i], juce::dontSendNotification);
        ks.label.setJustificationType(juce::Justification::centred);
        ks.label.setFont(juce::Font(10.f, juce::Font::bold));
        ks.label.setColour(juce::Label::textColourId, juce::Colours::lightgrey);
        addAndMakeVisible(ks.label);

        ks.attachment = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(
            proc_.apvts, kParamIds[i], ks.knob);
    }
}

void AmpSimEditor::paint(juce::Graphics& g)
{
    g.fillAll(juce::Colour(0xFF1A1A1A));

    // Header bar
    g.setColour(juce::Colour(0xFF111111));
    g.fillRect(0, 0, getWidth(), 28);

    g.setFont(juce::Font(14.f, juce::Font::bold));
    g.setColour(juce::Colour(0xFFE8A020));
    g.drawText("AMP SIM  //  5150-inspired", 0, 0, getWidth(), 28,
               juce::Justification::centred);
}

void AmpSimEditor::resized()
{
    const int w = getWidth();
    const int knobW = w / 6;
    const int knobH = getHeight() - 28 - 22;  // below header, above label
    const int labelH = 18;
    const int top = 34;

    for (int i = 0; i < 6; ++i)
    {
        int x = i * knobW;
        knobs_[i].knob.setBounds(x + 4, top, knobW - 8, knobH);
        knobs_[i].label.setBounds(x, top + knobH + 2, knobW, labelH);
    }
}
