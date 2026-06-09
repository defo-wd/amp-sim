#pragma once
#include "PreampBase.h"

// Mesa Boogie Dual Rectifier inspired (silicon/tight mode).
// Three cascaded stages, hard asymmetric clipping, tight inter-stage filters.
class PreampRectifier : public PreampBase {
public:
    void prepare(double sr) override {
        sampleRate_ = sr;
        juce::dsp::ProcessSpec spec { sr, 1, 1 };
        inputHP_.prepare(spec);
        interstageHP1_.prepare(spec);
        interstageHP2_.prepare(spec);
        presenceShelf_.prepare(spec);
        inputHP_.coefficients =
            juce::dsp::IIR::Coefficients<float>::makeHighPass(sr, 100.0, 0.7071);
        interstageHP1_.coefficients =
            juce::dsp::IIR::Coefficients<float>::makeHighPass(sr, 150.0, 0.7071);
        interstageHP2_.coefficients =
            juce::dsp::IIR::Coefficients<float>::makeHighPass(sr, 130.0, 0.7071);
        presenceShelf_.coefficients =
            juce::dsp::IIR::Coefficients<float>::makeHighShelf(sr, 4500.0, 0.7071, 1.0f);
    }

    void reset() override {
        inputHP_.reset(); interstageHP1_.reset();
        interstageHP2_.reset(); presenceShelf_.reset();
    }

    void process(float* data, int n, float gain, float presence, int /*ch*/) override {
        presenceShelf_.coefficients =
            juce::dsp::IIR::Coefficients<float>::makeHighShelf(
                sampleRate_, 4500.0, 0.7071,
                juce::Decibels::decibelsToGain(presence * 7.0f));

        const float d1 = 1.0f + gain * 35.0f;
        const float d2 = 1.0f + gain * 22.0f;
        const float d3 = 1.0f + gain * 8.0f;

        for (int i = 0; i < n; ++i) {
            float x = inputHP_.processSample(data[i]);
            x = asymClip(x * d1, 0.50f, 0.75f);
            x = interstageHP1_.processSample(x);
            x = asymClip(x * d2, 0.55f, 0.70f);
            x = interstageHP2_.processSample(x);
            x = std::tanh(x * d3 * 0.65f);
            x = presenceShelf_.processSample(x);
            data[i] = std::tanh(x);
        }
    }

private:
    juce::dsp::IIR::Filter<float> inputHP_, interstageHP1_, interstageHP2_, presenceShelf_;
};
