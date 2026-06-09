declare name "AmpSim Cabinet";
declare version "0.1";
declare description "Synthetic 4x12 cabinet — Celestion Vintage 30 approximation via resonant filters";

import("stdfaust.lib");

// ----------------------------------------------------------------
// Synthetic 4x12 cabinet impulse response approximation.
//
// Uses a bank of resonant bandpass filters tuned to the
// characteristic modes of a closed-back 4x12 cabinet loaded with
// Celestion Vintage 30 speakers:
//
//   Band 1: low body        60–200 Hz   (+1.6 dB)
//   Band 2: mid presence   800–3000 Hz  (0 dB)
//   Band 3: upper detail  3000–6000 Hz  (-10 dB)
//   HP cut:                 > 6 kHz     (speaker cone rolloff)
//
// NOTE: For production use, replace this module with a real IR
// loaded via juce::dsp::Convolution in the JUCE wrapper (Phase 3).
// Place IR .wav files in the ir/ directory.
// ----------------------------------------------------------------

// Band 1: low body — closed-back resonance
// Order 2 (biquad) for float32 numerical stability
lowBody = fi.bandpass(2, 60, 200) * 1.2;

// Band 2: mid presence — speaker midrange bloom
midPresence = fi.bandpass(2, 800, 3000);

// Band 3: upper air — cone breakup (heavily attenuated)
upperDetail = fi.bandpass(2, 3000, 6000) * 0.3;

// Speaker high-frequency rolloff above 6 kHz
highCut = fi.lowpass(2, 6000);

process = _ <: lowBody, midPresence, upperDetail :> _ : highCut;
