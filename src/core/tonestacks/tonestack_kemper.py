"""
Kemper-style active tonestack.

Based on Kemper Profiler Stack EQ official center frequencies:
  Bass   : low shelf  75 Hz,   S=0.25 (very wide, gentle slope)
  Middle : peak       640 Hz,  Q=0.33 (ultra-wide, 200–2 kHz affected)
  Treble : high shelf 7000 Hz, S=0.20 (much higher than Marshall's 2.5 kHz)

Key difference from passive (Marshall/Fender):
- Treble sits at 7 kHz so presence/midrange is untouched by the treble knob
- Active topology — all bands can boost as well as cut
- Mid is subtractive-biased by design (-7 to +5 dB) to match Kemper response
"""

import numpy as np
from scipy import signal
from .base import TonestackBase


class TonestackKemper(TonestackBase):

    def _rbj_low_shelf(self, x: np.ndarray, f0: float, db: float, S: float = 1.0) -> np.ndarray:
        """RBJ Audio EQ Cookbook low shelf with shelf slope parameter S."""
        A = 10 ** (db / 40.0)
        w0 = 2.0 * np.pi * f0 / self.sample_rate
        alpha = np.sin(w0) / 2.0 * np.sqrt((A + 1.0 / A) * (1.0 / S - 1.0) + 2.0)
        b0 =     A * ((A + 1) - (A - 1) * np.cos(w0) + 2 * np.sqrt(A) * alpha)
        b1 = 2 * A * ((A - 1) - (A + 1) * np.cos(w0))
        b2 =     A * ((A + 1) - (A - 1) * np.cos(w0) - 2 * np.sqrt(A) * alpha)
        a0 =          (A + 1) + (A - 1) * np.cos(w0) + 2 * np.sqrt(A) * alpha
        a1 =     -2 * ((A - 1) + (A + 1) * np.cos(w0))
        a2 =          (A + 1) + (A - 1) * np.cos(w0) - 2 * np.sqrt(A) * alpha
        sos = np.array([[b0/a0, b1/a0, b2/a0, 1.0, a1/a0, a2/a0]])
        return signal.sosfilt(sos, x)

    def _rbj_high_shelf(self, x: np.ndarray, f0: float, db: float, S: float = 1.0) -> np.ndarray:
        """RBJ Audio EQ Cookbook high shelf with shelf slope parameter S."""
        A = 10 ** (db / 40.0)
        w0 = 2.0 * np.pi * f0 / self.sample_rate
        alpha = np.sin(w0) / 2.0 * np.sqrt((A + 1.0 / A) * (1.0 / S - 1.0) + 2.0)
        b0 =     A * ((A + 1) + (A - 1) * np.cos(w0) + 2 * np.sqrt(A) * alpha)
        b1 =-2 * A * ((A - 1) + (A + 1) * np.cos(w0))
        b2 =     A * ((A + 1) + (A - 1) * np.cos(w0) - 2 * np.sqrt(A) * alpha)
        a0 =          (A + 1) - (A - 1) * np.cos(w0) + 2 * np.sqrt(A) * alpha
        a1 =      2 * ((A - 1) - (A + 1) * np.cos(w0))
        a2 =          (A + 1) - (A - 1) * np.cos(w0) - 2 * np.sqrt(A) * alpha
        sos = np.array([[b0/a0, b1/a0, b2/a0, 1.0, a1/a0, a2/a0]])
        return signal.sosfilt(sos, x)

    def process(
        self,
        audio: np.ndarray,
        bass: float = 0.5,
        mid: float = 0.5,
        treble: float = 0.5,
    ) -> np.ndarray:
        dtype = audio.dtype
        x = audio.astype(np.float64)

        # Bass: 75 Hz low shelf, very wide slope (S=0.25), -12/+12 dB
        bass_db = (bass - 0.5) * 24.0
        x = self._rbj_low_shelf(x, f0=75.0, db=bass_db, S=0.25)

        # Mid: 640 Hz peak, Q=0.33 (ultra-wide — affects 200–2k Hz).
        # Subtractive bias: center at 0.5 yields 0 dB, 0→-7 dB, 1→+5 dB
        mid_db = (mid - 0.5) * 12.0 if mid >= 0.5 else (mid - 0.5) * 14.0
        x = self._peak(x, freq=640.0, db=mid_db, q=0.33)

        # Treble: 7000 Hz high shelf, wide slope (S=0.20), -12/+12 dB
        # Sits far above presence zone — does NOT color 1–4 kHz like Marshall
        treble_db = (treble - 0.5) * 24.0
        x = self._rbj_high_shelf(x, f0=7000.0, db=treble_db, S=0.20)

        return x.astype(dtype)
