from abc import ABC, abstractmethod
import numpy as np
from scipy import signal
from scipy.signal import resample_poly


class PreampBase(ABC):
    OS_FACTOR = 4  # Oversample waveshapers 4x to suppress aliasing

    def __init__(self, sample_rate: int = 44100):
        self.sample_rate = sample_rate

    @abstractmethod
    def process(
        self,
        audio: np.ndarray,
        gain: float = 0.8,
        channel: str = "lead",
        presence: float = 0.5,
    ) -> np.ndarray: ...

    # ------------------------------------------------------------------
    # Nonlinear helpers
    # ------------------------------------------------------------------

    def _os_clip(self, x: np.ndarray, fn) -> np.ndarray:
        """Apply waveshaping fn at OS_FACTOR× sample rate to reduce aliasing."""
        n = len(x)
        up = resample_poly(x, self.OS_FACTOR, 1)
        return resample_poly(fn(up), 1, self.OS_FACTOR)[:n]

    @staticmethod
    def _envelope_follower(
        x: np.ndarray,
        attack_ms: float,
        release_ms: float,
        sr: int = 44100,
    ) -> np.ndarray:
        att = np.exp(-1.0 / (attack_ms  * sr / 1000.0))
        rel = np.exp(-1.0 / (release_ms * sr / 1000.0))
        env = np.empty_like(x, dtype=np.float64)
        level = 0.0
        for i in range(len(x)):
            s = abs(float(x[i]))
            coeff = att if s > level else rel
            level = coeff * level + (1.0 - coeff) * s
            env[i] = level
        return env

    def _dynamic_bias(
        self,
        x: np.ndarray,
        amount: float,
        attack_ms: float = 1.5,
        release_ms: float = 60.0,
    ) -> np.ndarray:
        """DC offset that tracks signal envelope — cathode bias excursion."""
        env = self._envelope_follower(np.abs(x), attack_ms, release_ms,
                                      self.sample_rate)
        return (env * amount).astype(x.dtype)

    @staticmethod
    def _asymmetric_clip(x: np.ndarray, pos: float, neg: float) -> np.ndarray:
        """Asymmetric tanh clipper — generates even-order harmonics."""
        out = np.empty_like(x)
        m = x >= 0
        out[m]  =  pos * np.tanh(x[m]  / pos)
        out[~m] = -neg * np.tanh(-x[~m] / neg)
        return out

    # ------------------------------------------------------------------
    # Linear filter helpers
    # ------------------------------------------------------------------

    def _highpass(self, x: np.ndarray, cutoff: float) -> np.ndarray:
        sos = signal.butter(2, cutoff, btype="high", fs=self.sample_rate, output="sos")
        return signal.sosfilt(sos, x)

    def _peak(self, x: np.ndarray, freq: float, db: float, q: float = 1.0) -> np.ndarray:
        A = 10 ** (db / 40)
        w0 = 2 * np.pi * freq / self.sample_rate
        alpha = np.sin(w0) / (2 * q)
        b0 = 1 + alpha * A;  b1 = -2 * np.cos(w0);  b2 = 1 - alpha * A
        a0 = 1 + alpha / A;  a1 = b1;                a2 = 1 - alpha / A
        sos = np.array([[b0/a0, b1/a0, b2/a0, 1.0, a1/a0, a2/a0]])
        return signal.sosfilt(sos, x)

    def _presence_shelf(
        self, x: np.ndarray, amount: float, freq: float, max_db: float
    ) -> np.ndarray:
        if amount < 0.01:
            return x
        g = 10 ** (amount * max_db / 20)
        sos = signal.butter(2, freq, btype="high", fs=self.sample_rate, output="sos")
        high = signal.sosfilt(sos, x)
        return x + high * (g - 1.0)
