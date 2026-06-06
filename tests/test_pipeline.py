"""
Unit tests for the amp-sim pipeline.
Run with: pytest tests/
"""

import numpy as np
import pytest
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).parent.parent))

from src.core.preamp import Preamp
from src.core.tonestack import Tonestack
from src.core.cabinet import Cabinet
from src.core.pipeline import Pipeline


SR = 44100
DURATION = 0.5  # seconds


def sine(freq: float = 440.0, sr: int = SR, duration: float = DURATION) -> np.ndarray:
    t = np.linspace(0, duration, int(sr * duration))
    return np.sin(2 * np.pi * freq * t).astype(np.float32)


# ------------------------------------------------------------------
# Preamp
# ------------------------------------------------------------------

class TestPreamp:
    def test_output_shape(self):
        pre = Preamp(SR)
        x = sine()
        y = pre.process(x)
        assert y.shape == x.shape

    def test_output_bounded(self):
        pre = Preamp(SR)
        x = sine() * 2.0          # intentionally hot input
        y = pre.process(x, gain=1.0)
        assert np.max(np.abs(y)) <= 1.0 + 1e-6

    def test_lead_louder_than_clean(self):
        pre = Preamp(SR)
        x = sine(amplitude := 0.5)
        lead = pre.process(x, gain=0.8, channel="lead")
        clean = pre.process(x, gain=0.8, channel="clean")
        assert np.mean(np.abs(lead)) > np.mean(np.abs(clean))

    def test_gain_increases_output(self):
        pre = Preamp(SR)
        x = sine() * 0.3
        low = pre.process(x, gain=0.2)
        high = pre.process(x, gain=0.9)
        assert np.mean(np.abs(high)) > np.mean(np.abs(low))


# ------------------------------------------------------------------
# Tonestack
# ------------------------------------------------------------------

class TestTonestack:
    def test_output_shape(self):
        ts = Tonestack(SR)
        x = sine()
        y = ts.process(x)
        assert y.shape == x.shape

    def test_bass_boost_increases_low_energy(self):
        ts = Tonestack(SR)
        # Use low-frequency sine
        x = sine(freq=80.0)
        low_bass = ts.process(x, bass=0.1)
        high_bass = ts.process(x, bass=0.9)
        assert np.mean(np.abs(high_bass)) > np.mean(np.abs(low_bass))


# ------------------------------------------------------------------
# Cabinet
# ------------------------------------------------------------------

class TestCabinet:
    def test_output_shape(self):
        cab = Cabinet(SR)
        x = sine()
        y = cab.process(x)
        assert y.shape == x.shape

    def test_ir_generated(self):
        cab = Cabinet(SR)
        assert len(cab.ir) > 0

    def test_silent_input_silent_output(self):
        cab = Cabinet(SR)
        x = np.zeros(SR, dtype=np.float32)
        y = cab.process(x)
        assert np.max(np.abs(y)) < 1e-6


# ------------------------------------------------------------------
# Pipeline
# ------------------------------------------------------------------

class TestPipeline:
    def _default_preset(self):
        return {
            "channel": "lead",
            "gain": 0.8,
            "bass": 0.5,
            "mid": 0.3,
            "treble": 0.6,
            "presence": 0.7,
            "volume": 0.8,
        }

    def test_output_shape(self):
        pipe = Pipeline(SR)
        x = sine()
        y = pipe.process(x, self._default_preset())
        assert y.shape == x.shape

    def test_output_bounded(self):
        pipe = Pipeline(SR)
        x = sine()
        y = pipe.process(x, self._default_preset())
        assert np.max(np.abs(y)) <= 1.0 + 1e-6

    def test_silent_input(self):
        pipe = Pipeline(SR)
        x = np.zeros(SR, dtype=np.float32)
        y = pipe.process(x, self._default_preset())
        assert np.max(np.abs(y)) < 1e-6
