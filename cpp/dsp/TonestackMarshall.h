#pragma once
#include "TonestackBase.h"

// Marshall JCM800 passive tonestack character.
// Mid is subtractive: amount=1 -> flat (0 dB), amount=0 -> -12 dB scoop at 700 Hz.
class TonestackMarshall : public TonestackBase {
public:
    void prepare(double sr) override {
        sampleRate_ = sr;
        juce::dsp::ProcessSpec spec { sr, 1, 1 };
        bass_.prepare(spec);   mid_.prepare(spec);   treble_.prepare(spec);
        bass_.coefficients   = makeLowShelf (sr, 80.0,   0.0f);
        mid_.coefficients    = makePeak     (sr, 700.0, 1.2f, 0.0f);
        treble_.coefficients = makeHighShelf(sr, 2500.0, 0.0f);
    }

    void reset() override { bass_.reset(); mid_.reset(); treble_.reset(); }

    void process(float* data, int n, float bass, float mid, float treble) override {
        bass_.coefficients   = makeLowShelf (sampleRate_, 80.0,
                                             (bass   - 0.5f) * 24.0f);
        // Passive notch: fully clockwise = flat, fully CCW = -12 dB
        mid_.coefficients    = makePeak     (sampleRate_, 700.0, 1.2f,
                                             (mid - 1.0f) * 12.0f);
        treble_.coefficients = makeHighShelf(sampleRate_, 2500.0,
                                             (treble - 0.5f) * 24.0f);
        for (int i = 0; i < n; ++i) {
            float x = bass_.processSample(data[i]);
            x = mid_.processSample(x);
            data[i] = treble_.processSample(x);
        }
    }

private:
    juce::dsp::IIR::Filter<float> bass_, mid_, treble_;
};
