#pragma once
#include "TonestackBase.h"

// Fender Twin Reverb tonestack character.
// Mid at 1 kHz (brighter than Marshall/5150), treble shelf at 5 kHz.
class TonestackFender : public TonestackBase {
public:
    void prepare(double sr) override {
        sampleRate_ = sr;
        juce::dsp::ProcessSpec spec { sr, 1, 1 };
        bass_.prepare(spec);   mid_.prepare(spec);   treble_.prepare(spec);
        bass_.coefficients   = makeLowShelf (sr, 80.0,   0.0f);
        mid_.coefficients    = makePeak     (sr, 1000.0, 0.9f, 0.0f);
        treble_.coefficients = makeHighShelf(sr, 5000.0, 0.0f);
    }

    void reset() override { bass_.reset(); mid_.reset(); treble_.reset(); }

    void process(float* data, int n, float bass, float mid, float treble) override {
        bass_.coefficients   = makeLowShelf (sampleRate_, 80.0,
                                             (bass   - 0.5f) * 20.0f);
        mid_.coefficients    = makePeak     (sampleRate_, 1000.0, 0.9f,
                                             (mid    - 0.5f) * 16.0f);
        treble_.coefficients = makeHighShelf(sampleRate_, 5000.0,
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
