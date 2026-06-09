"""
Cabinet simulator using Impulse Response (IR) convolution.

Ships with a built-in synthetic IR that approximates a 4x12 cabinet
with a Celestion Vintage 30-style response. Drop real IR .wav files
into the `ir/` directory and pass the path to use them instead.

Synthetic IR is generated via a series of resonant filters tuned to
the characteristic modes of a closed-back 4x12:
  - Low-frequency resonance: ~80 Hz
  - Mid-range presence peak: ~2.5 kHz
  - High rolloff above 6 kHz (speaker cone breakup)
"""

import numpy as np
from pathlib import Path
from scipy import signal
from scipy.io import wavfile


class Cabinet:
    def __init__(self, sample_rate: int = 44100, ir_path: str | None = None):
        self.sample_rate = sample_rate
        if ir_path:
            self.ir = self._load_ir(ir_path)
        else:
            self.ir = self._synthetic_ir()

    # ------------------------------------------------------------------
    # Public API
    # ------------------------------------------------------------------

    def process(self, audio: np.ndarray) -> np.ndarray:
        """Convolve audio with the cabinet IR."""
        dtype = audio.dtype
        x = audio.astype(np.float64)

        # FFT convolution for efficiency
        out = signal.fftconvolve(x, self.ir, mode="full")
        # Trim to original length
        out = out[: len(x)]

        # Normalise to prevent overs introduced by convolution
        peak = np.max(np.abs(out))
        if peak > 1e-6:
            out = out / peak * np.max(np.abs(x) + 1e-9)

        return out.astype(dtype)

    # ------------------------------------------------------------------
    # IR loading / generation
    # ------------------------------------------------------------------

    def _load_ir(self, path: str) -> np.ndarray:
        ir_path = Path(path)
        if not ir_path.exists():
            raise FileNotFoundError(f"IR file not found: {path}")
        sr, ir = wavfile.read(ir_path)
        ir = ir.astype(np.float64)
        if ir.ndim > 1:
            ir = ir.mean(axis=1)        # stereo → mono
        if sr != self.sample_rate:
            ratio = self.sample_rate / sr
            new_len = int(len(ir) * ratio)
            ir = signal.resample(ir, new_len)
        # Guitar cab IRs should be ≤300 ms; trim anything longer
        max_samples = int(self.sample_rate * 0.30)
        if len(ir) > max_samples:
            ir = ir[:max_samples]
        return ir / (np.max(np.abs(ir)) + 1e-9)

    def _synthetic_ir(self, duration_ms: float = 80.0) -> np.ndarray:
        """
        Generate a synthetic 4x12 cabinet IR.
        Tuned to approximate a Vintage 30 in a closed-back cab.
        """
        n = int(self.sample_rate * duration_ms / 1000)
        t = np.linspace(0, duration_ms / 1000, n)

        # Exponential decay envelope
        decay = np.exp(-t * 35)

        # Fundamental resonance + harmonics (filtered noise approach)
        rng = np.random.default_rng(42)
        noise = rng.standard_normal(n)

        # Band 1: low body 60–200 Hz
        sos1 = signal.butter(4, [60, 200], btype="band", fs=self.sample_rate, output="sos")
        band1 = signal.sosfilt(sos1, noise) * 1.2

        # Band 2: mid presence 800 Hz–3 kHz
        sos2 = signal.butter(4, [800, 3000], btype="band", fs=self.sample_rate, output="sos")
        band2 = signal.sosfilt(sos2, noise) * 1.0

        # Band 3: upper detail 3–6 kHz (attenuated — cone breakup)
        sos3 = signal.butter(4, [3000, 6000], btype="band", fs=self.sample_rate, output="sos")
        band3 = signal.sosfilt(sos3, noise) * 0.3

        # High cut above 6 kHz (speaker rolloff)
        sos_hc = signal.butter(4, 6000, btype="low", fs=self.sample_rate, output="sos")

        ir = signal.sosfilt(sos_hc, (band1 + band2 + band3) * decay)
        ir = ir / (np.max(np.abs(ir)) + 1e-9)
        return ir
