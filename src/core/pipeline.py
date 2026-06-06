"""
Signal chain pipeline.

Guitar signal flow:
  Input → Preamp → Tonestack → Cabinet → Output

Each stage is independently configurable.
Presets are loaded from JSON and passed as kwargs to each stage.
"""

import json
import numpy as np
from pathlib import Path

from .preamp import Preamp
from .tonestack import Tonestack
from .cabinet import Cabinet


class Pipeline:
    def __init__(self, sample_rate: int = 44100, ir_path: str | None = None):
        self.sample_rate = sample_rate
        self.preamp = Preamp(sample_rate)
        self.tonestack = Tonestack(sample_rate)
        self.cabinet = Cabinet(sample_rate, ir_path)

    # ------------------------------------------------------------------
    # Public API
    # ------------------------------------------------------------------

    def process(self, audio: np.ndarray, preset: dict) -> np.ndarray:
        """
        Run audio through the full signal chain.

        Args:
            audio:  Mono float32 array, normalised to [-1, 1]
            preset: Dict with keys matching each stage's parameters

        Returns:
            Processed mono float32 array
        """
        x = audio.astype(np.float32)

        # Normalise input
        peak = np.max(np.abs(x))
        if peak > 1e-6:
            x = x / peak

        # --- Preamp ---
        x = self.preamp.process(
            x,
            gain=preset.get("gain", 0.8),
            channel=preset.get("channel", "lead"),
            presence=preset.get("presence", 0.5),
        )

        # --- Tonestack ---
        x = self.tonestack.process(
            x,
            bass=preset.get("bass", 0.5),
            mid=preset.get("mid", 0.4),
            treble=preset.get("treble", 0.6),
        )

        # --- Cabinet ---
        x = self.cabinet.process(x)

        # --- Master volume ---
        x = x * preset.get("volume", 0.8)

        # Final clip guard
        x = np.clip(x, -1.0, 1.0)

        return x

    def load_preset(self, path: str) -> dict:
        preset_path = Path(path)
        if not preset_path.exists():
            raise FileNotFoundError(f"Preset not found: {path}")
        with open(preset_path) as f:
            return json.load(f)
