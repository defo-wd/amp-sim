#pragma once
#include <JuceHeader.h>
#include "CabinetIR.h"

class Cabinet {
public:
    void prepare(double sampleRate, int blockSize) {
        juce::dsp::ProcessSpec spec { sampleRate, (juce::uint32)blockSize, 1 };
        convolution_.prepare(spec);

        juce::AudioBuffer<float> buf(1, CabinetIR::length);
        buf.copyFrom(0, 0, CabinetIR::data, CabinetIR::length);
        convolution_.loadImpulseResponse(
            std::move(buf),
            CabinetIR::sampleRate,
            juce::dsp::Convolution::Stereo::no,
            juce::dsp::Convolution::Trim::no,
            juce::dsp::Convolution::Normalise::yes);
    }

    void reset() { convolution_.reset(); }

    int getLatency() const { return convolution_.getLatency(); }

    void process(float* data, int numSamples) {
        float* ch[1] = { data };
        juce::dsp::AudioBlock<float> block(ch, 1, (size_t)numSamples);
        juce::dsp::ProcessContextReplacing<float> ctx(block);
        convolution_.process(ctx);
    }

private:
    juce::dsp::Convolution convolution_;
};
