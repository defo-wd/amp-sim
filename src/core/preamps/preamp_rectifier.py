"""
Mesa Boogie Dual Rectifier inspired preamp (silicon/tight mode).

Three 12AX7 gain stages with hard asymmetric clipping.
4x oversampling eliminates the aliasing that was making the sound "plastic".
Dynamic bias shift adds the organic quality of real tube behaviour.
Tight inter-stage HP filters (150 / 130 Hz) define the punchy low-end.
"""

import numpy as np
from .base import PreampBase


class PreampRectifier(PreampBase):
    def process(
        self,
        audio: np.ndarray,
        gain: float = 0.8,
        channel: str = "lead",
        presence: float = 0.5,
    ) -> np.ndarray:
        x = audio.astype(np.float64)
        x = self._highpass(x, 100)

        if channel == "lead":
            x = self._lead_stages(x, gain)
        else:
            x = self._clean_stage(x, gain)

        x = self._presence_shelf(x, presence, freq=4500, max_db=7.0)
        x = self._asymmetric_clip(x, pos=0.90, neg=0.78)
        return x.astype(np.float32)

    def _lead_stages(self, x: np.ndarray, gain: float) -> np.ndarray:
        # Dynamic bias on input — cathode excursion on strong pick attacks
        bias = self._dynamic_bias(x, amount=0.09, attack_ms=1.0, release_ms=45.0)
        x = x + bias

        # Stage 1: hard asymmetric clip (aggressive rectifier character)
        drive1 = 1.0 + gain * 35.0
        x = self._os_clip(x * drive1,
                          lambda v: self._asymmetric_clip(v, 0.72, 0.58))
        x = self._highpass(x, 150)

        # Stage 2
        drive2 = 1.0 + gain * 22.0
        x = self._os_clip(x * drive2,
                          lambda v: self._asymmetric_clip(v, 0.68, 0.56))
        x = self._highpass(x, 130)

        # Stage 3: power amp coloring
        drive3 = 1.0 + gain * 8.0
        x = self._os_clip(x * drive3, lambda v: np.tanh(v * 0.65))
        return x

    def _clean_stage(self, x: np.ndarray, gain: float) -> np.ndarray:
        drive = 1.0 + gain * 10.0
        x = self._os_clip(x * drive, np.tanh)
        return x / drive * 2.0
