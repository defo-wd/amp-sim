declare name "AmpSim Preamp";
declare version "0.1";
declare description "5150-inspired preamp — two 12AX7 gain stages with asymmetric waveshaping";

import("stdfaust.lib");

// ----------------------------------------------------------------
// Parameters
// ----------------------------------------------------------------
gain     = hslider("gain [style:knob][tooltip:Preamp gain]",
                   0.8, 0.0, 1.0, 0.01);
presence = hslider("presence [style:knob][tooltip:High shelf at 4kHz post-preamp]",
                   0.5, 0.0, 1.0, 0.01);

// ----------------------------------------------------------------
// Asymmetric soft clipper — 12AX7 character
//   pos threshold: softer knee → even-order harmonics
//   neg threshold: harder knee → more odd-order harmonics
// ----------------------------------------------------------------
asymClip(tPos, tNeg) =
    _ <: (_ > 0) * tPos * ma.tanh(_ / tPos),
         (1 - (_ > 0)) * (-tNeg) * ma.tanh((0.0 - _) / tNeg)
    :> _;

// ----------------------------------------------------------------
// Presence control — high shelf boost at 4 kHz (up to +6 dB)
// ----------------------------------------------------------------
presenceBoost(amount) = _ <:
    _, fi.highpass(2, 4000) * (pow(10.0, amount * 6.0 / 20.0) - 1.0)
    :> _;

// ----------------------------------------------------------------
// Lead channel
//   Stage 1: high-gain drive + asymmetric clip
//   Inter-stage HP: removes DC bias and low mud
//   Stage 2: additional gain + soft clip
// ----------------------------------------------------------------
leadChannel(g) =
    fi.highpass(2, 80) :
    _ * (1.0 + g * 40.0) :
    asymClip(0.6, 0.8) :
    fi.highpass(2, 120) :
    _ * (1.0 + g * 20.0) :
    _ * 0.7 : ma.tanh;

// ----------------------------------------------------------------
// Clean channel — lower gain, gentle soft clip
// ----------------------------------------------------------------
cleanChannel(g) =
    fi.highpass(2, 80) :
    _ * (1.0 + g * 8.0) :
    ma.tanh;

// ----------------------------------------------------------------
// Main process (lead channel)
// Switch to cleanChannel(gain) for clean sound.
// ----------------------------------------------------------------
process =
    leadChannel(gain) :
    presenceBoost(presence) :
    ma.tanh;
