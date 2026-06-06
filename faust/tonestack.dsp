declare name "AmpSim Tonestack";
declare version "0.1";
declare description "5150 tonestack — Bass/Mid/Treble based on EVH 5150 circuit constants";

import("stdfaust.lib");

// ----------------------------------------------------------------
// Parameters
// Component values from traced 5150 schematic:
//   R1=250kΩ (treble), R2=1MΩ (mid, reverse-log), R3=25kΩ (bass)
//   C1=250pF, C2=20nF, C3=20nF
// ----------------------------------------------------------------
bass   = hslider("bass [style:knob][tooltip:Low shelf at 100Hz, ±12dB]",
                 0.5, 0.0, 1.0, 0.01);
mid    = hslider("mid [style:knob][tooltip:Peaking EQ at 500Hz (5150: scooped at noon)]",
                 0.5, 0.0, 1.0, 0.01);
treble = hslider("treble [style:knob][tooltip:High shelf at 3kHz, ±12dB]",
                 0.5, 0.0, 1.0, 0.01);

// ----------------------------------------------------------------
// dB → linear amplitude
// ----------------------------------------------------------------
db2lin(db) = pow(10.0, db / 20.0);

// ----------------------------------------------------------------
// Low shelf: boost/cut lows, leave highs unchanged
//   db > 0 → boost lows
//   db < 0 → cut lows
// ----------------------------------------------------------------
lowShelf(freq, db) = _ <:
    fi.lowpass(2, freq) * (db2lin(db) - 1.0),
    _
    :> _;

// ----------------------------------------------------------------
// High shelf: boost/cut highs, leave lows unchanged
// ----------------------------------------------------------------
highShelf(freq, db) = _ <:
    fi.highpass(2, freq) * (db2lin(db) - 1.0),
    _
    :> _;

// ----------------------------------------------------------------
// Derived dB amounts
//   Bass:   ±12 dB range
//   Mid:    -13…+7 dB (centre biased -3 dB for 5150 scoop character)
//   Treble: ±12 dB range
// ----------------------------------------------------------------
bassDB   = (bass   - 0.5) * 24.0;
midDB    = (mid    - 0.5) * 20.0 - 3.0;
trebleDB = (treble - 0.5) * 24.0;

// ----------------------------------------------------------------
// Main process
// fi.peak_eq(gainDB, freq, Q) — peaking biquad EQ
// ----------------------------------------------------------------
process =
    lowShelf(100.0, bassDB) :
    fi.peak_eq(midDB, 500.0, 0.8) :
    highShelf(3000.0, trebleDB);
