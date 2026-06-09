#pragma once
#include <JuceHeader.h>

class PreampBase {
public:
    virtual ~PreampBase() = default;
    virtual void prepare(double sampleRate) = 0;
    virtual void reset()  = 0;
    // channel: 0 = lead, 1 = clean
    virtual void process(float* data, int numSamples,
                         float gain, float presence, int channel) = 0;
protected:
    double sampleRate_ = 44100.0;

    static float asymClip(float x, float pos, float neg) noexcept {
        return (x >= 0.f) ?  pos * std::tanh(x / pos)
                           : -neg * std::tanh(-x / neg);
    }
};
