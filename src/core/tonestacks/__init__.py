from .tonestack_5150 import Tonestack5150
from .tonestack_marshall import TonestackMarshall
from .tonestack_fender import TonestackFender
from .tonestack_kemper import TonestackKemper

REGISTRY: dict[str, type] = {
    "5150":     Tonestack5150,
    "marshall": TonestackMarshall,
    "fender":   TonestackFender,
    "kemper":   TonestackKemper,
}


def get_tonestack(name: str, sample_rate: int = 44100):
    cls = REGISTRY.get(name)
    if cls is None:
        raise ValueError(f"Unknown tonestack model '{name}'. Available: {list(REGISTRY)}")
    return cls(sample_rate)
