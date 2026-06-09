#pragma once
#include <JuceHeader.h>

class TonestackBase {
public:
    virtual ~TonestackBase() = default;
    virtual void prepare(double sampleRate) = 0;
    virtual void reset()  = 0;
    virtual void process(float* data, int numSamples,
                         float bass, float mid, float treble) = 0;
protected:
    double sampleRate_ = 44100.0;

    using Coeffs = juce::dsp::IIR::Coefficients<float>;

    static Coeffs::Ptr makeLowShelf(double sr, double freq, float db) {
        return Coeffs::makeLowShelf(sr, freq, 0.7071,
                                    juce::Decibels::decibelsToGain(db));
    }
    static Coeffs::Ptr makeHighShelf(double sr, double freq, float db) {
        return Coeffs::makeHighShelf(sr, freq, 0.7071,
                                     juce::Decibels::decibelsToGain(db));
    }
    static Coeffs::Ptr makePeak(double sr, double freq, float q, float db) {
        return Coeffs::makePeakFilter(sr, freq, q,
                                      juce::Decibels::decibelsToGain(db));
    }
};
