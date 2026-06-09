"""
EVH 5150 inspired preamp (original model).

Updated:
- 4x oversampling on both gain stages.
- Dynamic DC bias shift (cathode excursion) on strong pick attacks.
- Asymmetric clip ratios unchanged (pos=0.6, neg=0.8) — 5150 character.
"""

import numpy as np
from .base import PreampBase


class Preamp5150(PreampBase):
    def process(
        self,
        audio: np.ndarray,
        gain: float = 0.8,
        channel: str = "lead",
        presence: float = 0.5,
    ) -> np.ndarray:
        x = audio.astype(np.float64)
        x = self._highpass(x, 80)

        if channel == "lead":
            x = self._lead_channel(x, gain)
        else:
            x = self._clean_channel(x, gain)

        x = self._presence_shelf(x, presence, freq=4000, max_db=6.0)
        x = self._asymmetric_clip(x, pos=0.92, neg=0.80)
        return x.astype(np.float32)

    def _lead_channel(self, x: np.ndarray, gain: float) -> np.ndarray:
        bias = self._dynamic_bias(x, amount=0.06, attack_ms=1.5, release_ms=55.0)
        x = x + bias

        drive1 = 1.0 + gain * 40.0
        x = self._os_clip(x * drive1,
                          lambda v: self._asymmetric_clip(v, pos=0.80, neg=0.62))
        x = self._highpass(x, 120)

        drive2 = 1.0 + gain * 20.0
        x = self._os_clip(x * drive2, lambda v: np.tanh(v * 0.7))
        return x

    def _clean_channel(self, x: np.ndarray, gain: float) -> np.ndarray:
        drive = 1.0 + gain * 8.0
        x = self._os_clip(x * drive, np.tanh)
        return x / drive * 2.0
