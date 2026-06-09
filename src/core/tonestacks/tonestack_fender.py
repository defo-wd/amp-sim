"""
Fender Twin Reverb tonestack.

More interactive and gentler than Marshall / 5150:
- Bass:   low shelf at 80 Hz, ±10 dB (gentle)
- Mid:    peak at 1 kHz, ±8 dB (higher than 5150's 500 Hz)
- Treble: high shelf at 5 kHz, ±12 dB (brighter character)
"""

import numpy as np
from .base import TonestackBase


class TonestackFender(TonestackBase):
    def process(
        self,
        audio: np.ndarray,
        bass: float = 0.5,
        mid: float = 0.5,
        treble: float = 0.5,
    ) -> np.ndarray:
        dtype = audio.dtype
        x = audio.astype(np.float64)
        x = self._low_shelf(x,  freq=80,   db=(bass   - 0.5) * 20.0)
        x = self._peak(     x,  freq=1000, db=(mid    - 0.5) * 16.0, q=0.9)
        x = self._high_shelf(x, freq=5000, db=(treble - 0.5) * 24.0)
        return x.astype(dtype)
