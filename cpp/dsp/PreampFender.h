#pragma once
#include "PreampBase.h"

// Fender Twin Reverb inspired clean preamp.
// Single stage, x/(1+|x|) soft clip, bright cap effect.
class PreampFender : public PreampBase {
public:
    void prepare(double sr) override {
        sampleRate_ = sr;
        juce::dsp::ProcessSpec spec { sr, 1, 1 };
        inputHP_.prepare(spec);
        brightCap_.prepare(spec);
        presenceShelf_.prepare(spec);
        inputHP_.coefficients =
            juce::dsp::IIR::Coefficients<float>::makeHighPass(sr, 60.0, 0.7071);
        brightCap_.coefficients =
            juce::dsp::IIR::Coefficients<float>::makeHighShelf(sr, 6000.0, 0.7071, 1.0f);
        presenceShelf_.coefficients =
            juce::dsp::IIR::Coefficients<float>::makeHighShelf(sr, 5000.0, 0.7071, 1.0f);
    }

    void reset() override {
        inputHP_.reset(); brightCap_.reset(); presenceShelf_.reset();
    }

    void process(float* data, int n, float gain, float presence, int /*ch*/) override {
        float brightDb = std::max(0.0f, 0.65f - gain) * (4.0f / 0.65f);
        brightCap_.coefficients =
            juce::dsp::IIR::Coefficients<float>::makeHighShelf(
                sampleRate_, 6000.0, 0.7071,
                juce::Decibels::decibelsToGain(brightDb));
        presenceShelf_.coefficients =
            juce::dsp::IIR::Coefficients<float>::makeHighShelf(
                sampleRate_, 5000.0, 0.7071,
                juce::Decibels::decibelsToGain(presence * 4.0f));

        const float drive    = 1.0f + gain * 6.0f;
        const float invDrive = 1.0f / std::max(drive * 0.38f, 1.0f);

        for (int i = 0; i < n; ++i) {
            float x = inputHP_.processSample(data[i]);
            x = brightCap_.processSample(x);
            x = x * drive / (1.0f + std::abs(x * drive) * 0.55f) * invDrive;
            x = presenceShelf_.processSample(x);
            data[i] = std::tanh(x * 0.9f);
        }
    }

private:
    juce::dsp::IIR::Filter<float> inputHP_, brightCap_, presenceShelf_;
};
