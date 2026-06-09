from abc import ABC, abstractmethod
import numpy as np
from scipy import signal


class TonestackBase(ABC):
    def __init__(self, sample_rate: int = 44100):
        self.sample_rate = sample_rate

    @abstractmethod
    def process(
        self,
        audio: np.ndarray,
        bass: float = 0.5,
        mid: float = 0.5,
        treble: float = 0.5,
    ) -> np.ndarray: ...

    def _low_shelf(self, x: np.ndarray, freq: float, db: float) -> np.ndarray:
        g = 10 ** (db / 40)
        sos = signal.butter(2, freq, btype="low", fs=self.sample_rate, output="sos")
        low = signal.sosfilt(sos, x)
        return low * g + (x - low)

    def _high_shelf(self, x: np.ndarray, freq: float, db: float) -> np.ndarray:
        g = 10 ** (db / 40)
        sos = signal.butter(2, freq, btype="high", fs=self.sample_rate, output="sos")
        high = signal.sosfilt(sos, x)
        return high * g + (x - high)

    def _peak(self, x: np.ndarray, freq: float, db: float, q: float = 1.0) -> np.ndarray:
        A = 10 ** (db / 40)
        w0 = 2 * np.pi * freq / self.sample_rate
        alpha = np.sin(w0) / (2 * q)
        b0 = 1 + alpha * A;  b1 = -2 * np.cos(w0);  b2 = 1 - alpha * A
        a0 = 1 + alpha / A;  a1 = b1;                a2 = 1 - alpha / A
        sos = np.array([[b0/a0, b1/a0, b2/a0, 1.0, a1/a0, a2/a0]])
        return signal.sosfilt(sos, x)
