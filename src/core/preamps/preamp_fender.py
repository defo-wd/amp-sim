"""
Fender Twin Reverb inspired clean preamp.

Single ECC83 stage, x/(1+|x|) soft clip preserves dynamics.
Very subtle dynamic bias (0.03) — just enough to give the clean
tone some "life" without obvious colour change.
4x oversampling eliminates aliasing even at low gain settings.
Bright cap effect: HF sparkle decreases naturally as gain increases.
"""

import numpy as np
from .base import PreampBase


class PreampFender(PreampBase):
    def process(
        self,
        audio: np.ndarray,
        gain: float = 0.3,
        channel: str = "clean",
        presence: float = 0.5,
    ) -> np.ndarray:
        x = audio.astype(np.float64)
        x = self._highpass(x, 60)

        # Bright cap: HF sparkle that decreases with gain (authentic behaviour)
        bright = max(0.0, 0.65 - gain)
        x = self._bright_cap(x, bright)

        # Very subtle dynamic bias — "alive" clean without distortion character
        bias = self._dynamic_bias(x, amount=0.03, attack_ms=2.0, release_ms=80.0)
        x = x + bias

        drive    = 1.0 + gain * 6.0
        invDrive = 1.0 / max(drive * 0.38, 1.0)

        # Soft saturation: x/(1+|x|) — smoother than tanh, preserves dynamics
        x = self._os_clip(x * drive,
                          lambda v: v / (1.0 + np.abs(v) * 0.55))
        x = x * invDrive

        x = self._presence_shelf(x, presence, freq=5000, max_db=4.0)
        x = np.tanh(x * 0.9)
        return x.astype(np.float32)

    def _bright_cap(self, x: np.ndarray, amount: float) -> np.ndarray:
        if amount < 0.01:
            return x
        from scipy import signal
        g   = 10 ** (amount * 4.0 / 20)
        sos = signal.butter(2, 6000, btype="high", fs=self.sample_rate, output="sos")
        return x + signal.sosfilt(sos, x) * (g - 1.0)
