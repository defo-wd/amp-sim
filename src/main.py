#!/usr/bin/env python3
"""
amp-sim CLI

Usage:
    python -m src.main input.wav output.wav
    python -m src.main input.wav output.wav --preset src/presets/bz_lead.json
    python -m src.main input.wav output.wav --gain 0.9 --mid 0.2 --presence 0.8
"""

import argparse
import sys
from pathlib import Path

import numpy as np
from scipy.io import wavfile

from .core.pipeline import Pipeline


def load_wav(path: str) -> tuple[int, np.ndarray]:
    sr, data = wavfile.read(path)
    data = data.astype(np.float32)
    # Normalise int formats
    if data.dtype == np.int16:
        data = data / 32768.0
    elif data.dtype == np.int32:
        data = data / 2147483648.0
    # Stereo → mono
    if data.ndim > 1:
        data = data.mean(axis=1)
    return sr, data


def save_wav(path: str, sr: int, data: np.ndarray) -> None:
    out = (np.clip(data, -1.0, 1.0) * 32767).astype(np.int16)
    wavfile.write(path, sr, out)


def main() -> None:
    parser = argparse.ArgumentParser(description="5150-inspired amp simulator")
    parser.add_argument("input", help="Input WAV file (dry guitar)")
    parser.add_argument("output", help="Output WAV file")
    parser.add_argument("--preset", help="Path to preset JSON", default=None)
    parser.add_argument("--ir", help="Path to cabinet IR WAV", default=None)
    parser.add_argument("--gain", type=float, default=None)
    parser.add_argument("--bass", type=float, default=None)
    parser.add_argument("--mid", type=float, default=None)
    parser.add_argument("--treble", type=float, default=None)
    parser.add_argument("--presence", type=float, default=None)
    parser.add_argument("--volume", type=float, default=None)
    parser.add_argument("--channel", choices=["lead", "clean"], default=None)
    args = parser.parse_args()

    # Load audio
    if not Path(args.input).exists():
        print(f"Error: input file not found: {args.input}", file=sys.stderr)
        sys.exit(1)

    sr, audio = load_wav(args.input)
    print(f"Loaded: {args.input}  ({sr} Hz, {len(audio)/sr:.2f}s)")

    # Build pipeline
    pipeline = Pipeline(sample_rate=sr, ir_path=args.ir)

    # Load preset or use defaults
    default_preset_path = Path(__file__).parent / "presets" / "bz_lead.json"
    if args.preset:
        preset = pipeline.load_preset(args.preset)
    elif default_preset_path.exists():
        preset = pipeline.load_preset(str(default_preset_path))
    else:
        preset = {}

    # CLI overrides
    for key in ("gain", "bass", "mid", "treble", "presence", "volume", "channel"):
        val = getattr(args, key)
        if val is not None:
            preset[key] = val

    print(f"Preset: {preset.get('_name', 'custom')}")
    print(f"  channel={preset.get('channel','lead')}  gain={preset.get('gain',0.8):.2f}  "
          f"bass={preset.get('bass',0.5):.2f}  mid={preset.get('mid',0.4):.2f}  "
          f"treble={preset.get('treble',0.6):.2f}  presence={preset.get('presence',0.5):.2f}")

    # Process
    print("Processing...")
    output = pipeline.process(audio, preset)

    # Save
    save_wav(args.output, sr, output)
    print(f"Saved: {args.output}")


if __name__ == "__main__":
    main()
