#pragma once
#include "PreampBase.h"

// Marshall JCM800 2203 inspired.
// Symmetric tanh stages + input mid-hump -> warmer, vocal-friendly crunch.
class PreampJCM800 : public PreampBase {
public:
    void prepare(double sr) override {
        sampleRate_ = sr;
        juce::dsp::ProcessSpec spec { sr, 1, 1 };
        inputHP_.prepare(spec);
        midHump_.prepare(spec);
        interstageHP_.prepare(spec);
        presenceShelf_.prepare(spec);
        inputHP_.coefficients =
            juce::dsp::IIR::Coefficients<float>::makeHighPass(sr, 70.0, 0.7071);
        // Characteristic 750 Hz input network peak (+2.5 dB, Q=0.9)
        midHump_.coefficients =
            juce::dsp::IIR::Coefficients<float>::makePeakFilter(
                sr, 750.0, 0.9, juce::Decibels::decibelsToGain(2.5f));
        interstageHP_.coefficients =
            juce::dsp::IIR::Coefficients<float>::makeHighPass(sr, 100.0, 0.7071);
        presenceShelf_.coefficients =
            juce::dsp::IIR::Coefficients<float>::makeHighShelf(sr, 3500.0, 0.7071, 1.0f);
    }

    void reset() override {
        inputHP_.reset(); midHump_.reset();
        interstageHP_.reset(); presenceShelf_.reset();
    }

    void process(float* data, int n, float gain, float presence, int /*ch*/) override {
        presenceShelf_.coefficients =
            juce::dsp::IIR::Coefficients<float>::makeHighShelf(
                sampleRate_, 3500.0, 0.7071,
                juce::Decibels::decibelsToGain(presence * 5.0f));

        const float d1 = 1.0f + gain * 18.0f;
        const float d2 = 1.0f + gain * 12.0f;

        for (int i = 0; i < n; ++i) {
            float x = inputHP_.processSample(data[i]);
            x = midHump_.processSample(x);
            x = std::tanh(x * d1);                 // symmetric (more even harmonics)
            x = interstageHP_.processSample(x);
            x = std::tanh(x * d2 * 0.8f);
            x = presenceShelf_.processSample(x);
            data[i] = std::tanh(x);
        }
    }

private:
    juce::dsp::IIR::Filter<float> inputHP_, midHump_, interstageHP_, presenceShelf_;
};
