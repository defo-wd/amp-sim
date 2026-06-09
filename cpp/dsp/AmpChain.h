#pragma once
#include "Preamp5150.h"
#include "PreampJCM800.h"
#include "PreampRectifier.h"
#include "PreampFender.h"
#include "Tonestack5150.h"
#include "TonestackMarshall.h"
#include "TonestackFender.h"
#include "Cabinet.h"

struct AmpParams {
    float inputVol  = 1.0f;
    float gain      = 0.8f;
    float bass      = 0.5f;
    float mid       = 0.4f;
    float treble    = 0.6f;
    float presence  = 0.5f;
    float volume    = 0.8f;
    int   channel   = 0;   // 0 = lead, 1 = clean
    int   preampIdx = 0;   // 0=5150  1=JCM800  2=Rectifier  3=Fender
    int   tsIdx     = 0;   // 0=5150  1=Marshall  2=Fender
};

class AmpChain {
public:
    void prepare(double sampleRate, int blockSize) {
        sampleRate_ = sampleRate;
        // Prepare every model so switching is instant
        for (auto* p : preamps_) p->prepare(sampleRate);
        for (auto* t : ts_)      t->prepare(sampleRate);
        cabinet_.prepare(sampleRate, blockSize);
        lastPreamp_ = lastTs_ = -1;
    }

    void reset() {
        for (auto* p : preamps_) p->reset();
        for (auto* t : ts_)      t->reset();
        cabinet_.reset();
    }

    int getCabinetLatency() const { return cabinet_.getLatency(); }

    void process(float* data, int numSamples, const AmpParams& p) {
        juce::FloatVectorOperations::multiply(data, p.inputVol, numSamples);

        auto* pre = selectPreamp(p.preampIdx);
        pre->process(data, numSamples, p.gain, p.presence, p.channel);

        auto* ts = selectTs(p.tsIdx);
        ts->process(data, numSamples, p.bass, p.mid, p.treble);

        cabinet_.process(data, numSamples);

        juce::FloatVectorOperations::multiply(data, p.volume, numSamples);

        for (int i = 0; i < numSamples; ++i)
            data[i] = juce::jlimit(-1.0f, 1.0f, data[i]);
    }

private:
    Preamp5150      p5150_;
    PreampJCM800    pJCM_;
    PreampRectifier pRect_;
    PreampFender    pFender_;
    PreampBase*     preamps_[4] { &p5150_, &pJCM_, &pRect_, &pFender_ };

    Tonestack5150     t5150_;
    TonestackMarshall tMarsh_;
    TonestackFender   tFender_;
    TonestackBase*    ts_[3] { &t5150_, &tMarsh_, &tFender_ };

    Cabinet cabinet_;
    double  sampleRate_ = 44100.0;
    int     lastPreamp_ = -1;
    int     lastTs_     = -1;

    PreampBase* selectPreamp(int idx) {
        int i = juce::jlimit(0, 3, idx);
        if (i != lastPreamp_) { preamps_[i]->reset(); lastPreamp_ = i; }
        return preamps_[i];
    }
    TonestackBase* selectTs(int idx) {
        int i = juce::jlimit(0, 2, idx);
        if (i != lastTs_) { ts_[i]->reset(); lastTs_ = i; }
        return ts_[i];
    }
};
