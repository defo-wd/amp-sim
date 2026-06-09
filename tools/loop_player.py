"""Loop a WAV file into the AmpSim PulseAudio null sink."""
import sys
import subprocess
import numpy as np
import soundfile as sf

PULSE_SERVER = "unix:/mnt/wslg/runtime-dir/pulse/native"
SINK = "ampsim_input"

def main(wav_path: str) -> None:
    data, sr = sf.read(wav_path, dtype="float32", always_2d=False)
    if data.ndim > 1:
        data = data[:, 0]

    print(f"Looping: {wav_path}  ({sr} Hz, {len(data)/sr:.1f}s)")
    print("Ctrl-C to stop.")

    pacat = subprocess.Popen(
        ["pacat", "--playback",
         f"--server={PULSE_SERVER}",
         f"--device={SINK}",
         "--format=float32le",
         f"--rate={sr}",
         "--channels=1"],
        stdin=subprocess.PIPE,
    )

    try:
        while True:
            pacat.stdin.write(data.tobytes())
            pacat.stdin.flush()
    except (KeyboardInterrupt, BrokenPipeError):
        pacat.terminate()

if __name__ == "__main__":
    if len(sys.argv) < 2:
        print(f"Usage: python3 {sys.argv[0]} <file.wav>")
        sys.exit(1)
    main(sys.argv[1])
