declare name "AmpSim";
declare version "0.1";
declare description "5150-inspired amp sim — full signal chain (preamp → tonestack → cabinet)";
declare author "defo-wd";

import("stdfaust.lib");

// ================================================================
// Parameters
// ================================================================
gain     = hslider("gain [style:knob][tooltip:Preamp gain]",         0.85, 0.0, 1.0, 0.01);
bass     = hslider("bass [style:knob][tooltip:Low shelf 100Hz]",     0.55, 0.0, 1.0, 0.01);
mid      = hslider("mid [style:knob][tooltip:Peaking EQ 500Hz]",     0.30, 0.0, 1.0, 0.01);
treble   = hslider("treble [style:knob][tooltip:High shelf 3kHz]",   0.65, 0.0, 1.0, 0.01);
presence = hslider("presence [style:knob][tooltip:High shelf 4kHz]", 0.75, 0.0, 1.0, 0.01);
volume   = hslider("volume [style:knob][tooltip:Output level]",      0.80, 0.0, 1.0, 0.01);

// ================================================================
// Preamp
// ================================================================
asymClip(tPos, tNeg) =
    _ <: (_ > 0) * tPos * ma.tanh(_ / tPos),
         (1 - (_ > 0)) * (-tNeg) * ma.tanh((0.0 - _) / tNeg)
    :> _;

presenceBoost(amount) = _ <:
    _, fi.highpass(2, 4000) * (pow(10.0, amount * 6.0 / 20.0) - 1.0)
    :> _;

preamp(g, pres) =
    fi.highpass(2, 80) :
    _ * (1.0 + g * 40.0) :
    asymClip(0.6, 0.8) :
    fi.highpass(2, 120) :
    _ * (1.0 + g * 20.0) :
    _ * 0.7 : ma.tanh :
    presenceBoost(pres) :
    ma.tanh;

// ================================================================
// Tonestack
// ================================================================
db2lin(db) = pow(10.0, db / 20.0);

lowShelf(freq, db) = _ <:
    fi.lowpass(2, freq) * (db2lin(db) - 1.0), _
    :> _;

highShelf(freq, db) = _ <:
    fi.highpass(2, freq) * (db2lin(db) - 1.0), _
    :> _;

tonestack(b, m, t) =
    lowShelf(100.0,  (b - 0.5) * 24.0) :
    fi.peak_eq((m - 0.5) * 20.0 - 3.0, 500.0, 0.8) :
    highShelf(3000.0, (t - 0.5) * 24.0);

// ================================================================
// Cabinet (synthetic — replace with IR convolution in JUCE layer)
// ================================================================
cabinet =
    _ <: fi.bandpass(2, 60,   200)  * 1.2,
         fi.bandpass(2, 800,  3000),
         fi.bandpass(2, 3000, 6000) * 0.3
    :> _ : fi.lowpass(2, 6000);

// ================================================================
// Full signal chain
// ================================================================
process =
    preamp(gain, presence) :
    tonestack(bass, mid, treble) :
    cabinet :
    _ * volume :
    ma.tanh;
