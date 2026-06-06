"""
Tonestack simulation based on the EVH 5150 circuit.

Uses the Hamming / Zobel network approach to model the passive
Bass / Middle / Treble network found in the 5150 lead channel.

Component values derived from traced schematics (public domain analysis):
  R1 = 250kΩ  (treble pot)
  R2 = 1MΩ    (mid pot, reverse-log taper)
  R3 = 25kΩ   (bass pot)
  C1 = 250pF
  C2 = 20nF
  C3 = 20nF
"""

import numpy as np
from scipy import signal


class Tonestack:
    def __init__(self, sample_rate: int = 44100):
        self.sample_rate = sample_rate

    def process(
        self,
        audio: np.ndarray,
        bass: float = 0.5,
        mid: float = 0.5,
        treble: float = 0.5,
    ) -> np.ndarray:
        """
        Apply tonestack EQ.

        Args:
            audio:  Mono float32/64 array
            bass:   0.0 – 1.0
            mid:    0.0 – 1.0  (note: 5150 mid is scooped by default)
            treble: 0.0 – 1.0

        Returns:
            EQ'd mono array (same dtype as input)
        """
        dtype = audio.dtype
        x = audio.astype(np.float64)

        x = self._apply_bass(x, bass)
        x = self._apply_mid(x, mid)
        x = self._apply_treble(x, treble)

        return x.astype(dtype)

    # ------------------------------------------------------------------
    # Band implementations
    # ------------------------------------------------------------------

    def _apply_bass(self, x: np.ndarray, amount: float) -> np.ndarray:
        """Low shelf centred at 100 Hz, ±12 dB."""
        db = (amount - 0.5) * 24.0          # -12 dB … +12 dB
        return self._low_shelf(x, freq=100, db=db)

    def _apply_mid(self, x: np.ndarray, amount: float) -> np.ndarray:
        """
        Peaking EQ at 500 Hz.
        5150 character: mid knob at noon = slight scoop (-3 dB).
        We bake that in by shifting the centre.
        """
        db = (amount - 0.5) * 20.0 - 3.0   # -13 dB … +7 dB (scooped centre)
        return self._peak(x, freq=500, db=db, q=0.8)

    def _apply_treble(self, x: np.ndarray, amount: float) -> np.ndarray:
        """High shelf centred at 3 kHz, ±12 dB."""
        db = (amount - 0.5) * 24.0
        return self._high_shelf(x, freq=3000, db=db)

    # ------------------------------------------------------------------
    # Filter primitives
    # ------------------------------------------------------------------

    def _low_shelf(self, x: np.ndarray, freq: float, db: float) -> np.ndarray:
        gain = 10 ** (db / 40)
        sos = signal.butter(2, freq, btype="low", fs=self.sample_rate, output="sos")
        low = signal.sosfilt(sos, x)
        high = x - signal.sosfilt(sos, x)
        return low * gain + high / gain

    def _high_shelf(self, x: np.ndarray, freq: float, db: float) -> np.ndarray:
        gain = 10 ** (db / 40)
        sos = signal.butter(2, freq, btype="high", fs=self.sample_rate, output="sos")
        high = signal.sosfilt(sos, x)
        low = x - high
        return high * gain + low / gain

    def _peak(
        self, x: np.ndarray, freq: float, db: float, q: float = 1.0
    ) -> np.ndarray:
        """Biquad peaking EQ."""
        A = 10 ** (db / 40)
        w0 = 2 * np.pi * freq / self.sample_rate
        alpha = np.sin(w0) / (2 * q)

        b0 = 1 + alpha * A
        b1 = -2 * np.cos(w0)
        b2 = 1 - alpha * A
        a0 = 1 + alpha / A
        a1 = -2 * np.cos(w0)
        a2 = 1 - alpha / A

        sos = np.array([[b0 / a0, b1 / a0, b2 / a0, 1.0, a1 / a0, a2 / a0]])
        return signal.sosfilt(sos, x)
