"""
Marshall JCM800 tonestack.

Passive network character:
- Bass: low shelf at 80 Hz, punchier fundamental than 5150
- Mid:  subtractive notch at 700 Hz (classic passive mid stack)
        amount=0 → -12 dB scoop; amount=1 → flat (0 dB)
        Never adds mids beyond unity — authentic passive behaviour
- Treble: high shelf at 2.5 kHz (lower crossover than 5150)
"""

import numpy as np
from .base import TonestackBase


class TonestackMarshall(TonestackBase):
    def process(
        self,
        audio: np.ndarray,
        bass: float = 0.5,
        mid: float = 0.5,
        treble: float = 0.5,
    ) -> np.ndarray:
        dtype = audio.dtype
        x = audio.astype(np.float64)
        x = self._low_shelf(x,  freq=80,   db=(bass   - 0.5) * 24.0)
        # Mid is subtractive: amount=1 → flat, amount=0 → -12 dB notch
        x = self._peak(     x,  freq=700,  db=(mid    - 1.0) * 12.0, q=1.2)
        x = self._high_shelf(x, freq=2500, db=(treble - 0.5) * 24.0)
        return x.astype(dtype)
