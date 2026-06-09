"""
Schroeder / Freeverb-style algorithmic reverb.

Architecture (classic Schroeder-Moorer):
  Input → 8 parallel feedback comb filters (with HF damping)
        → sum
        → tone lowpass
        → 4 series allpass filters
        → wet/dry mix

This avoids the granular texture of noise-IR convolution reverb.
Comb filters produce smooth sinusoidal decays; allpass filters
diffuse the reflections without colouring the frequency response.

Parameters
----------
wet   : 0.0–1.0  wet/dry mix
size  : 0.0–1.0  room size  (controls feedback coefficient)
tone  : 0.0–1.0  reverb brightness (0=dark 2kHz, 1=bright 8kHz)
"""

import numpy as np
from scipy.signal import lfilter, butter, sosfilt


# Freeverb delay constants (samples @ 44100 Hz)
_COMB_DELAYS_44  = [1116, 1188, 1277, 1356, 1422, 1491, 1557, 1617]
_AP_DELAYS_44    = [556, 441, 341, 225]
_PREDELAY_MS     = 12.0   # ms — keeps dry transient separate from tail


class Reverb:
    def __init__(self, sample_rate: int = 44100):
        self.sr = sample_rate
        scale = sample_rate / 44100.0
        self._comb_delays = [max(1, int(d * scale)) for d in _COMB_DELAYS_44]
        self._ap_delays   = [max(1, int(d * scale)) for d in _AP_DELAYS_44]
        self._pre_samples = int(sample_rate * _PREDELAY_MS / 1000)

    def process(
        self,
        audio: np.ndarray,
        wet: float = 0.20,
        size: float = 0.35,
        tone: float = 0.50,
    ) -> np.ndarray:
        if wet < 0.005:
            return audio

        x = audio.astype(np.float64)

        # Pre-delay — shifts tail away from dry attack
        pre = np.zeros(len(x) + self._pre_samples)
        pre[self._pre_samples:] = x
        pre = pre[:len(x)]

        # Feedback coefficient: 0.84 (small room) – 0.97 (large hall)
        feedback = 0.84 + size * 0.13

        # Damping: how much HF bleeds into the comb feedback
        # Higher damping → darker, faster HF decay
        damping = 0.30 + (1.0 - tone) * 0.45   # 0.30 – 0.75

        # 8 parallel damped comb filters → sum
        rev = np.zeros_like(pre)
        for d in self._comb_delays:
            rev += self._damped_comb(pre, d, feedback, damping)
        rev /= len(self._comb_delays)

        # Tone shaping (global lowpass on the tail)
        cutoff = 2000.0 + tone * 6000.0
        sos = butter(2, min(cutoff, self.sr * 0.48), btype="low",
                     fs=self.sr, output="sos")
        rev = sosfilt(sos, rev)

        # 4 series allpass filters (diffusion)
        for d in self._ap_delays:
            rev = self._allpass(rev, d, g=0.5)

        out = x * (1.0 - wet) + rev * wet
        return out.astype(audio.dtype)

    # ------------------------------------------------------------------

    def _damped_comb(self, x: np.ndarray, delay: int,
                     feedback: float, damping: float) -> np.ndarray:
        """
        Feedback comb filter: y[n] = x[n] + g * y[n-delay]

        Since the only feedback lag is exactly `delay` (no intermediate lags),
        we can vectorize by processing the signal in non-overlapping blocks of
        `delay` samples. Each block depends only on the previous block — no
        Python per-sample loop needed.

        HF damping is approximated as a post-comb one-pole lowpass.
        """
        g = feedback * (1.0 - damping * 0.5)
        n = len(x)
        y = x.copy()
        for start in range(delay, n, delay):
            end = min(start + delay, n)
            y[start:end] += g * y[start - delay : end - delay]

        # One-pole lowpass for HF damping character
        pole = damping * 0.55
        y = lfilter([1.0 - pole], [1.0, -pole], y)
        return y

    def _allpass(self, x: np.ndarray, delay: int, g: float) -> np.ndarray:
        """
        Schroeder allpass: y[n] = -g·x[n] + x[n-D] + g·y[n-D]
        Same sparse-feedback trick — vectorized over delay-sized blocks.
        """
        n = len(x)
        y = -g * x.copy()
        if delay < n:
            y[delay:] += x[:n - delay]          # x[n-D] term (fixed delay, vectorized)
        for start in range(delay, n, delay):     # g·y[n-D] feedback term
            end = min(start + delay, n)
            y[start:end] += g * y[start - delay : end - delay]
        return y
