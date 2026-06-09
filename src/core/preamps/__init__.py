from .preamp_5150 import Preamp5150
from .preamp_jcm800 import PreampJCM800
from .preamp_rectifier import PreampRectifier
from .preamp_fender import PreampFender

REGISTRY: dict[str, type] = {
    "5150":       Preamp5150,
    "jcm800":     PreampJCM800,
    "rectifier":  PreampRectifier,
    "fender":     PreampFender,
}


def get_preamp(name: str, sample_rate: int = 44100):
    cls = REGISTRY.get(name)
    if cls is None:
        raise ValueError(f"Unknown preamp model '{name}'. Available: {list(REGISTRY)}")
    return cls(sample_rate)
