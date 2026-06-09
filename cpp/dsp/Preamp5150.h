#pragma once
#include "PreampBase.h"

class Preamp5150 : public PreampBase {
public:
    void prepare(double sr) override {
        sampleRate_ = sr;
        juce::dsp::ProcessSpec spec { sr, 1, 1 };
        inputHP_.prepare(spec);
        interstageHP_.prepare(spec);
        presenceShelf_.prepare(spec);
        inputHP_.coefficients =
            juce::dsp::IIR::Coefficients<float>::makeHighPass(sr, 80.0, 0.7071);
        interstageHP_.coefficients =
            juce::dsp::IIR::Coefficients<float>::makeHighPass(sr, 120.0, 0.7071);
        presenceShelf_.coefficients =
            juce::dsp::IIR::Coefficients<float>::makeHighShelf(sr, 4000.0, 0.7071, 1.0f);
    }

    void reset() override {
        inputHP_.reset(); interstageHP_.reset(); presenceShelf_.reset();
    }

    void process(float* data, int n, float gain, float presence, int /*ch*/) override {
        presenceShelf_.coefficients =
            juce::dsp::IIR::Coefficients<float>::makeHighShelf(
                sampleRate_, 4000.0, 0.7071,
                juce::Decibels::decibelsToGain(presence * 6.0f));

        const float d1 = 1.0f + gain * 40.0f;
        const float d2 = 1.0f + gain * 20.0f;

        for (int i = 0; i < n; ++i) {
            float x = inputHP_.processSample(data[i]);
            x = asymClip(x * d1, 0.6f, 0.8f);
            x = interstageHP_.processSample(x);
            x = std::tanh(x * d2 * 0.7f);
            x = presenceShelf_.processSample(x);
            data[i] = std::tanh(x);
        }
    }

private:
    juce::dsp::IIR::Filter<float> inputHP_, interstageHP_, presenceShelf_;
};
