"""
Stereo chorus — modulated delay line.

Parameters
----------
wet   : 0.0–1.0  wet level (0 = bypass)
rate  : 0.0–1.0  LFO speed  → 0.1–3.0 Hz
depth : 0.0–1.0  modulation depth → 2–8 ms delay swing
"""

import numpy as np


class Chorus:
    def __init__(self, sample_rate: int = 44100):
        self.sr = sample_rate

    def process(
        self,
        audio: np.ndarray,
        wet: float = 0.30,
        rate: float = 0.35,
        depth: float = 0.40,
    ) -> np.ndarray:
        if wet < 0.005:
            return audio

        lfo_hz = 0.1 + rate * 2.9          # 0.1–3.0 Hz
        delay_swing = 0.002 + depth * 0.006 # 2–8 ms
        base_delay = 0.010                  # 10 ms base delay

        n = len(audio)
        t = np.arange(n) / self.sr

        # Two LFO voices (90° apart) for a wide stereo-ish effect
        # Summed to mono since our signal is mono at this stage
        lfo_l = np.sin(2.0 * np.pi * lfo_hz * t)
        lfo_r = np.sin(2.0 * np.pi * lfo_hz * t + np.pi / 2.0)
        delay_l = base_delay + delay_swing * lfo_l  # seconds
        delay_r = base_delay + delay_swing * lfo_r

        x = audio.astype(np.float64)

        def _delayed(sig, delay_sec):
            idx = np.arange(n, dtype=np.float64) - delay_sec * self.sr
            idx = np.clip(idx, 0, n - 1)
            # Linear interpolation
            idx_lo = idx.astype(np.int64)
            idx_hi = np.minimum(idx_lo + 1, n - 1)
            frac = idx - idx_lo
            return sig[idx_lo] * (1.0 - frac) + sig[idx_hi] * frac

        chorus = (_delayed(x, delay_l) + _delayed(x, delay_r)) * 0.5
        out = x * (1.0 - wet) + chorus * wet
        return out.astype(audio.dtype)
