"""
EVH 5150 tonestack (original model).

Component values from traced schematics:
  R1=250kΩ (treble), R2=1MΩ (mid, reverse-log), R3=25kΩ (bass)
  C1=250pF, C2=20nF, C3=20nF
"""

import numpy as np
from .base import TonestackBase


class Tonestack5150(TonestackBase):
    def process(
        self,
        audio: np.ndarray,
        bass: float = 0.5,
        mid: float = 0.5,
        treble: float = 0.5,
    ) -> np.ndarray:
        dtype = audio.dtype
        x = audio.astype(np.float64)
        x = self._low_shelf(x,  freq=100,  db=(bass   - 0.5) * 24.0)
        x = self._peak(     x,  freq=500,  db=(mid    - 0.5) * 20.0 - 3.0, q=0.8)
        x = self._high_shelf(x, freq=3000, db=(treble - 0.5) * 24.0)
        return x.astype(dtype)
