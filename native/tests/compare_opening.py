"""Compare physical screens at identical script ticks, without retiming."""
from pathlib import Path
import sys
import numpy as np

FRAME = np.dtype([("state", "<u4", (4,)), ("rgb", "<u2", (384, 256))])


def compare(directory, dump, timing=False):
    states = np.loadtxt(directory / "states.txt", dtype=np.int64, ndmin=2)
    images = np.load(directory / "images.npy", mmap_mode="r")
    if states.shape != (len(images), 5) or images.shape[1:] != (384, 256):
        raise ValueError("inconsistent EUR capture")
    draws = 320
    if timing:
        clock = np.loadtxt(directory / "timing.txt", dtype=np.int64, ndmin=2)
        draws = 1 + np.count_nonzero(np.diff(clock[:, 5]))
    if dump.stat().st_size != draws * FRAME.itemsize:
        raise ValueError("incomplete opening")
    host = np.memmap(dump, mode="r", dtype=FRAME)
    if not np.array_equal(host["state"][:, 0], np.arange(1, draws + 1)):
        raise ValueError("non-consecutive native capture")
    count = 0
    exact = np.zeros(2, dtype=int)
    first_rgb = first_hand = None
    print("tick native eur top bottom hands_pc hands_eur")
    for frame in host:
        n, tick, a, b = map(int, frame["state"])
        # Report every repeated display. Never select the closest picture.
        for j in np.flatnonzero(states[:, 1] == tick):
            ds, _, _, x, y = map(int, states[j])
            errors = (images[j] != frame["rgb"]).reshape(2, -1).sum(axis=1)
            print(tick, n, ds, *errors, f"{a}/{b}", f"{x}/{y}")
            if first_rgb is None and errors.any():
                first_rgb = tick, n, ds
            if first_hand is None and (a, b) != (x, y):
                first_hand = tick, n, ds
            exact += errors == 0
            count += 1
    if not count:
        raise ValueError("no shared ticks")
    h, r = host["state"][:, 1], states[:, 1]
    print("pairs", count, "exact per screen", *exact)
    print("unique ticks shared", len(np.intersect1d(h, r)),
          "native only", len(np.setdiff1d(h, r)), "EUR only", len(np.setdiff1d(r, h)))
    print("first RGB", first_rgb, "first hand size", first_hand)


if __name__ == "__main__":
    compare(Path(sys.argv[1]), Path(sys.argv[2]), sys.argv[3:] == ["--timing"])
