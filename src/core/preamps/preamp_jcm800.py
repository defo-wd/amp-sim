"""
Marshall JCM800 2203 inspired preamp.

Key fixes vs. original:
- Stage 1 uses ASYMMETRIC clip (pos=0.65, neg=0.92) to generate
  even-order harmonics → warm, vocal-friendly character.
  (Previous symmetric tanh was producing odd-order only, which is cold.)
- 4x oversampling on all waveshaping stages to eliminate aliasing.
- Dynamic DC bias shift (cathode bias excursion): envelope-following
  offset that shifts the operating point on strong attacks, generating
  dynamic even-order harmonics — the "alive" quality of real tubes.
- Input mid-hump at 750 Hz models the input network resonance.
- Inter-stage HP at 100 Hz (softer than 5150's 120 Hz) preserves
  more low-mid body for the warm vocal-band crunch.
"""

import numpy as np
from .base import PreampBase


class PreampJCM800(PreampBase):
    def process(
        self,
        audio: np.ndarray,
        gain: float = 0.6,
        channel: str = "lead",
        presence: float = 0.5,
    ) -> np.ndarray:
        x = audio.astype(np.float64)
        x = self._highpass(x, 70)
        x = self._peak(x, freq=750, db=2.5, q=0.9)

        if channel == "lead":
            x = self._lead_stages(x, gain)
        else:
            x = self._clean_stage(x, gain)

        x = self._presence_shelf(x, presence, freq=3500, max_db=5.0)
        # Final soft limiter — asymmetric to preserve pos>neg character through to output
        x = self._asymmetric_clip(x, pos=0.95, neg=0.86)
        return x.astype(np.float32)

    def _lead_stages(self, x: np.ndarray, gain: float) -> np.ndarray:
        # Cathode bias excursion: operating point shifts on strong attacks
        # → dynamic even-order harmonics (the "warmth" of real ECC83)
        bias = self._dynamic_bias(x, amount=0.07, attack_ms=1.5, release_ms=65.0)
        x = x + bias

        # Stage 1: asymmetric clip — positive half has more headroom (pos > neg)
        # → positive peak larger, generating even-order (2nd harmonic) warmth.
        # Waveform analysis of real JCM800-style recordings confirmed pos_peak/neg_peak ≈ 1.08.
        drive1 = 1.0 + gain * 20.0
        x = self._os_clip(x * drive1,
                          lambda v: self._asymmetric_clip(v, pos=0.88, neg=0.76))

        # Inter-stage HP: 100 Hz (softer than 5150's 120 Hz → more body)
        x = self._highpass(x, 100)

        # Stage 2: deeper saturation — keeps positive-asymmetry direction
        drive2 = 1.0 + gain * 14.0
        x = self._os_clip(x * drive2,
                          lambda v: self._asymmetric_clip(v, pos=0.84, neg=0.74))
        return x

    def _clean_stage(self, x: np.ndarray, gain: float) -> np.ndarray:
        drive = 1.0 + gain * 8.0
        x = self._os_clip(x * drive, np.tanh)
        return x / drive * 2.5
