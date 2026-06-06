"""
5150-inspired preamp simulation.

Based on the EVH 5150 circuit topology:
- Two 12AX7 gain stages with asymmetric clipping
- Input filter mimicking the guitar input impedance interaction
- Lead channel character: high gain, tight low end, scooped mids
"""

import numpy as np
from scipy import signal


class Preamp:
    def __init__(self, sample_rate: int = 44100):
        self.sample_rate = sample_rate

    # ------------------------------------------------------------------
    # Public API
    # ------------------------------------------------------------------

    def process(
        self,
        audio: np.ndarray,
        gain: float = 0.8,
        channel: str = "lead",
        presence: float = 0.5,
    ) -> np.ndarray:
        """
        Process audio through the preamp stages.

        Args:
            audio:    Mono float32 array, normalised to [-1, 1]
            gain:     0.0 – 1.0  (maps to preamp gain staging)
            channel:  'clean' | 'lead'
            presence: 0.0 – 1.0  (high-frequency emphasis after clipping)

        Returns:
            Processed mono float32 array
        """
        x = audio.astype(np.float64)

        # Input high-pass: 80 Hz, removes unwanted low-end mud
        x = self._highpass(x, cutoff=80)

        if channel == "lead":
            x = self._lead_channel(x, gain)
        else:
            x = self._clean_channel(x, gain)

        # Presence control (shelving boost around 4 kHz)
        x = self._presence(x, presence)

        # Soft-clip output stage to prevent digital overs
        x = np.tanh(x)

        return x.astype(np.float32)

    # ------------------------------------------------------------------
    # Channel implementations
    # ------------------------------------------------------------------

    def _lead_channel(self, x: np.ndarray, gain: float) -> np.ndarray:
        """
        High-gain lead channel.
        Two cascaded gain stages with asymmetric waveshaping,
        interleaved with inter-stage filtering.
        """
        # Stage 1 — hard drive into asymmetric clipper
        drive1 = 1.0 + gain * 40.0          # up to 41× voltage gain
        x = x * drive1
        x = self._asymmetric_clip(x, pos=0.6, neg=0.8)

        # Inter-stage high-pass: removes DC bias and low mud
        x = self._highpass(x, cutoff=120)

        # Stage 2 — additional gain, symmetrical soft clip
        drive2 = 1.0 + gain * 20.0
        x = x * drive2
        x = np.tanh(x * 0.7)

        # Output attenuator back to sane level
        x = x / (drive1 * drive2) * 8.0

        return x

    def _clean_channel(self, x: np.ndarray, gain: float) -> np.ndarray:
        """
        Clean channel — lower gain, gentle soft clip.
        """
        drive = 1.0 + gain * 8.0
        x = x * drive
        x = np.tanh(x)
        x = x / drive * 2.0
        return x

    # ------------------------------------------------------------------
    # Waveshaping
    # ------------------------------------------------------------------

    def _asymmetric_clip(
        self, x: np.ndarray, pos: float = 0.6, neg: float = 0.8
    ) -> np.ndarray:
        """
        Asymmetric soft clipper mimicking 12AX7 behaviour.
        Positive and negative half-cycles clip at different thresholds,
        generating even-order harmonics characteristic of the 5150.
        """
        out = np.copy(x)
        # Positive half: softer knee
        mask_pos = x > 0
        out[mask_pos] = pos * np.tanh(x[mask_pos] / pos)
        # Negative half: harder knee → more odd harmonics
        mask_neg = x < 0
        out[mask_neg] = -neg * np.tanh(-x[mask_neg] / neg)
        return out

    # ------------------------------------------------------------------
    # Filters
    # ------------------------------------------------------------------

    def _highpass(self, x: np.ndarray, cutoff: float) -> np.ndarray:
        sos = signal.butter(
            2, cutoff, btype="high", fs=self.sample_rate, output="sos"
        )
        return signal.sosfilt(sos, x)

    def _presence(self, x: np.ndarray, amount: float) -> np.ndarray:
        """High-shelf boost around 4 kHz (presence control)."""
        if amount < 0.01:
            return x
        db_boost = amount * 6.0          # up to +6 dB
        gain_linear = 10 ** (db_boost / 20)
        sos = signal.butter(
            2, 4000, btype="high", fs=self.sample_rate, output="sos"
        )
        high = signal.sosfilt(sos, x)
        return x + high * (gain_linear - 1.0)
