"""
Signal chain pipeline.

  [Definition EQ] → Preamp → [Clarity] → Tonestack → [Sag] → Cabinet → [Chorus] → [Reverb]

Definition (pre-gain, 0–1): high shelf at 1.5 kHz applied before the preamp
  waveshaper. Low = low harmonics distort first (vintage). High = upper
  harmonics distort first (modern/tight). Inspired by Kemper Definition.

Clarity (post-gain, 0–1): subtle mid-scoop at 700 Hz applied after the
  preamp distortion. Makes distortion feel more transparent and articulate.
  Inspired by Kemper Clarity parameter.

Power Amp Sag: envelope-following gain reduction simulating power supply
voltage drop under load. High sag = vintage feel / bloom.
Low sag = tight, modern metal response.
"""

import json
import numpy as np
from pathlib import Path
from scipy import signal as sp_signal

from .preamps import get_preamp
from .tonestacks import get_tonestack
from .preamps.base import PreampBase
from .cabinet import Cabinet
from .effects.reverb import Reverb
from .effects.chorus import Chorus


_IR_DIR = Path(__file__).parent.parent.parent / "ir"

# Default IR per preamp model — highest-gain models → 4x12 closed-back
_DEFAULT_IR: dict[str, str] = {
    "5150":      "4x12",
    "rectifier": "4x12",
    "jcm800":    "4x12",
    "fender":    "v30_1x12",
}


class Pipeline:
    def __init__(self, sample_rate: int = 44100, ir_path: str | None = None):
        self.sample_rate = sample_rate
        self._explicit_ir = ir_path          # constructor override (legacy)
        self._preamp_cache:   dict[str, object] = {}
        self._tonestack_cache: dict[str, object] = {}
        self._cabinet_cache:  dict[str | None, Cabinet] = {}
        self._reverb  = Reverb(sample_rate)
        self._chorus  = Chorus(sample_rate)

    def process(self, audio: np.ndarray, preset: dict) -> np.ndarray:
        x = audio.astype(np.float32)
        if x.ndim > 1:
            x = x.mean(axis=1)      # stereo → mono

        # Calibrate to a fixed RMS target — preserves picking dynamics.
        # Peak normalisation (former approach) made every note hit the preamp
        # at the same level, killing touch sensitivity entirely.
        rms = np.sqrt(np.mean(x ** 2))
        if rms > 1e-6:
            x = x * (0.025 / rms)

        preamp_name = preset.get("_preamp", "5150")
        preamp    = self._get_preamp(preamp_name)
        tonestack = self._get_tonestack(preset.get("_tonestack", "5150"))
        cabinet   = self._get_cabinet(preset.get("_ir"), preamp_name)

        # Definition: pre-gain spectral tilt — shapes which harmonics distort first
        definition = preset.get("definition", 0.5)
        if abs(definition - 0.5) > 0.02:
            x = self._apply_definition(x, definition)

        x = preamp.process(
            x,
            gain=preset.get("gain", 0.8),
            channel=preset.get("channel", "lead"),
            presence=preset.get("presence", 0.5),
        )

        # Clarity: post-distortion mid transparency
        clarity = preset.get("clarity", 0.0)
        if clarity > 0.02:
            x = self._apply_clarity(x, clarity)

        x = tonestack.process(
            x,
            bass=preset.get("bass", 0.5),
            mid=preset.get("mid", 0.4),
            treble=preset.get("treble", 0.6),
        )

        # Power Amp Sag — simulates power supply voltage sag under load
        sag = preset.get("sag", 0.0)
        if sag > 0.005:
            x = self._apply_sag(x, sag)

        x = cabinet.process(x)

        # Spatial effects (post-cabinet)
        chorus_wet = preset.get("chorus", 0.0)
        if chorus_wet > 0.005:
            x = self._chorus.process(
                x,
                wet=chorus_wet,
                rate=preset.get("chorus_rate", 0.35),
                depth=preset.get("chorus_depth", 0.40),
            )

        reverb_wet = preset.get("reverb", 0.0)
        if reverb_wet > 0.005:
            x = self._reverb.process(
                x,
                wet=reverb_wet,
                size=preset.get("reverb_size", 0.35),
                tone=preset.get("reverb_tone", 0.5),
            )

        x = x * preset.get("volume", 0.8)
        x = np.clip(x, -1.0, 1.0)
        return x

    def load_preset(self, path: str) -> dict:
        p = Path(path)
        if not p.exists():
            raise FileNotFoundError(f"Preset not found: {path}")
        with open(p) as f:
            return json.load(f)

    # ------------------------------------------------------------------

    def _apply_definition(self, x: np.ndarray, definition: float) -> np.ndarray:
        """
        Pre-gain spectral tilt (Kemper Definition concept).
        0.0 = vintage: -6 dB at 1.5 kHz shelf → lower harmonics distort most
        0.5 = neutral
        1.0 = modern: +6 dB at 1.5 kHz shelf → upper harmonics distort most
        """
        db = (definition - 0.5) * 12.0
        g = 10 ** (db / 40.0)
        sos = sp_signal.butter(2, 1500.0, btype="high", fs=self.sample_rate, output="sos")
        high = sp_signal.sosfilt(sos, x.astype(np.float64))
        out = high * g + (x.astype(np.float64) - high)
        return out.astype(np.float32)

    def _apply_clarity(self, x: np.ndarray, clarity: float) -> np.ndarray:
        """
        Post-distortion mid transparency (Kemper Clarity concept).
        Cuts ~700 Hz mid slightly so distortion sounds less woolly/forward.
        clarity = 0 → no effect, clarity = 1 → -4 dB at 700 Hz, Q=0.5
        """
        db = -clarity * 4.0
        fs = float(self.sample_rate)
        w0 = 2.0 * np.pi * 700.0 / fs
        A = 10 ** (db / 40.0)
        alpha = np.sin(w0) / (2.0 * 0.5)
        b0 = 1 + alpha * A;  b1 = -2 * np.cos(w0);  b2 = 1 - alpha * A
        a0 = 1 + alpha / A;  a1 = b1;                a2 = 1 - alpha / A
        sos = np.array([[b0/a0, b1/a0, b2/a0, 1.0, a1/a0, a2/a0]])
        return sp_signal.sosfilt(sos, x.astype(np.float64)).astype(np.float32)

    def _apply_sag(self, x: np.ndarray, sag: float) -> np.ndarray:
        """
        Power supply voltage sag.
        Strong attacks reduce gain (attack_ms slow so bloom is preserved),
        recovering over ~200ms — creates the "elastic" feel of a tube amp.
        """
        env = PreampBase._envelope_follower(
            np.abs(x).astype(np.float64),
            attack_ms=8.0,
            release_ms=200.0,
            sr=self.sample_rate,
        )
        gain = 1.0 / (1.0 + env * sag * 1.5)
        return (x * np.clip(gain, 0.25, 1.0)).astype(np.float32)

    def _get_preamp(self, name: str):
        if name not in self._preamp_cache:
            self._preamp_cache[name] = get_preamp(name, self.sample_rate)
        return self._preamp_cache[name]

    def _get_tonestack(self, name: str):
        if name not in self._tonestack_cache:
            self._tonestack_cache[name] = get_tonestack(name, self.sample_rate)
        return self._tonestack_cache[name]

    def _get_cabinet(self, ir_key: str | None, preamp_name: str) -> Cabinet:
        # Explicit constructor override takes precedence
        if self._explicit_ir is not None:
            cache_key = self._explicit_ir
            if cache_key not in self._cabinet_cache:
                self._cabinet_cache[cache_key] = Cabinet(self.sample_rate, self._explicit_ir)
            return self._cabinet_cache[cache_key]

        # Resolve IR name: preset key → default for preamp → synthetic
        name = ir_key or _DEFAULT_IR.get(preamp_name)
        if name:
            ir_path = _IR_DIR / f"{name}.wav"
            if not ir_path.exists():
                name = None     # file missing → fall back to synthetic
        cache_key = name
        if cache_key not in self._cabinet_cache:
            path_arg = str(_IR_DIR / f"{name}.wav") if name else None
            self._cabinet_cache[cache_key] = Cabinet(self.sample_rate, path_arg)
        return self._cabinet_cache[cache_key]
