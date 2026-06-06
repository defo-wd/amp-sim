# amp-sim

[![CI](https://github.com/defo-wd/amp-sim/actions/workflows/ci.yml/badge.svg)](https://github.com/defo-wd/amp-sim/actions/workflows/ci.yml)

5150-inspired amp simulator — Phase 1 prototype (Python).

## Signal chain

```
Dry guitar WAV
  → Preamp      (gain staging, asymmetric waveshaping, 12AX7 character)
  → Tonestack   (Bass / Mid / Treble — 5150 circuit constants)
  → Cabinet     (IR convolution — synthetic 4x12 / Vintage 30)
  → Output WAV
```

## Quick start

```bash
# Install dependencies
pip install -r requirements.txt

# Run with default BZ Lead preset
python -m src.main dry_guitar.wav wet_guitar.wav

# Custom parameters
python -m src.main dry_guitar.wav wet_guitar.wav \
  --gain 0.9 --mid 0.2 --presence 0.8 --channel lead

# Use a real cabinet IR
python -m src.main dry_guitar.wav wet_guitar.wav \
  --ir path/to/your_cabinet.wav

# Run tests
pytest tests/
```

## Presets

| File | Description |
|---|---|
| `src/presets/bz_lead.json` | B'z / Matsumoto-inspired lead — high gain, scooped mids, cranked presence |

### Preset parameters

| Key | Range | Description |
|---|---|---|
| `channel` | `lead` / `clean` | Amp channel |
| `gain` | 0.0 – 1.0 | Preamp gain |
| `bass` | 0.0 – 1.0 | Low shelf at 100 Hz |
| `mid` | 0.0 – 1.0 | Peaking EQ at 500 Hz (5150: scooped at noon) |
| `treble` | 0.0 – 1.0 | High shelf at 3 kHz |
| `presence` | 0.0 – 1.0 | High shelf at 4 kHz (post-preamp) |
| `volume` | 0.0 – 1.0 | Output level |

## Using a real IR

Drop any mono/stereo 44.1 kHz WAV IR into the `ir/` directory and pass it with `--ir`:

```bash
python -m src.main input.wav output.wav --ir ir/my_cab.wav
```

Free IR packs: Celestion Plus, OwnHammer, LRS Free Pack.

## Roadmap

- [ ] Phase 1 (now): Python prototype — verify tone direction
- [ ] Phase 2: Port DSP core to Faust (auto-generated C++)
- [ ] Phase 3: JUCE wrapper → VST3 / AU plugin
- [ ] Phase 4: Simple UI (2-knob mode + preset browser)
