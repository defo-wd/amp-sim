#pragma once
#include "TonestackBase.h"

class Tonestack5150 : public TonestackBase {
public:
    void prepare(double sr) override {
        sampleRate_ = sr;
        juce::dsp::ProcessSpec spec { sr, 1, 1 };
        bass_.prepare(spec);   mid_.prepare(spec);   treble_.prepare(spec);
        bass_.coefficients   = makeLowShelf (sr, 100.0,   0.0f);
        mid_.coefficients    = makePeak     (sr, 500.0,  0.8f, -3.0f);
        treble_.coefficients = makeHighShelf(sr, 3000.0,  0.0f);
    }

    void reset() override { bass_.reset(); mid_.reset(); treble_.reset(); }

    void process(float* data, int n, float bass, float mid, float treble) override {
        bass_.coefficients   = makeLowShelf (sampleRate_, 100.0,
                                             (bass   - 0.5f) * 24.0f);
        mid_.coefficients    = makePeak     (sampleRate_, 500.0, 0.8f,
                                             (mid    - 0.5f) * 20.0f - 3.0f);
        treble_.coefficients = makeHighShelf(sampleRate_, 3000.0,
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
