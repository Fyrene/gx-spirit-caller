"""Compare isolated UpdateJanken calls with an independent clean-boot trace."""
import sys
from pathlib import Path

def records(path, tag):
    for line in Path(path).read_text(errors="replace").splitlines():
        if line.startswith(tag+" "):
            yield list(map(int,line.split()[1:]))

fields="tick frame duelStep firstPlayer rng looks state step phase timer hand opponentHand figureX playerChoice opponentChoice order result".split()
expected=[r[:6]+r[7:] for r in records(sys.argv[1],"janken") if 43441<=r[0]<=43986]
if [r[0] for r in expected]!=list(range(43441,43987)):
    sys.exit("Incomplete reference")
actual=list(records(sys.argv[2],"update"))
if len(actual)!=2*len(expected):
    sys.exit(f"Expected two complete replays, got {len(actual)} updates")
for host,start in (("Linux",0),("Wine",len(expected))):
    for ref,run in zip(expected,actual[start:],strict=False):
        if ref!=run:
            sys.exit(f"{host} {ref[0]} mismatches (field, reference, actual) "+
                     str([(f,x,y) for f,x,y in zip(fields,ref,run,strict=True) if x!=y]))
    print(host,len(expected),"updates match across",len(fields)-1,"fields")

if len(sys.argv) > 3:
    import numpy as np
    directory, linux, wine = map(Path, sys.argv[3:])
    ticks = np.loadtxt(directory / "janken.txt", dtype=int, usecols=0)
    images = np.load(directory / "janken.npy", mmap_mode="r")
    if len(images) != len(ticks):
        sys.exit("Incomplete video reference")
    indices = np.flatnonzero((ticks >= 43441) & (ticks <= 43986))
    if not np.array_equal(ticks[indices], np.arange(43441, 43987)):
        sys.exit("Unexpected video timeline")
    reference = images.reshape(len(images), 2, 192, 256)
    for path in linux, wine:
        actual = np.memmap(path, mode="r", dtype="<u2").reshape(len(indices), 2, 192, 256)
        errors = np.array([(frame != reference[i]).sum(axis=(1, 2))
                           for frame, i in zip(actual, indices, strict=True)])
        print(path, "exact upper/lower", (errors == 0).sum(axis=0), "pixels different", errors.sum(axis=0))
        if errors.any():
            first = np.flatnonzero(errors.any(axis=1))[0]
            sys.exit(f"First difference at {ticks[indices[first]]}: {errors[first]}")
