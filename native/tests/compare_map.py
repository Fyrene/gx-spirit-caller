"""First DS display per distinct game counter. No best-fitting frame search."""
from pathlib import Path
import sys
import numpy as np

root = Path(sys.argv[1])
ref = np.loadtxt(root / 'map.txt', dtype=np.int64)
starts = np.flatnonzero(np.diff(ref[:, 2])) + 1
if not np.all(np.diff(ref[:, 2]) >= 0) or not np.all(np.diff(ref[starts, 2]) == 1):
    raise ValueError('Missing game update')
if any(ref[i, 1] for i in range(1, len(ref)) if ref[i, 2] == ref[i-1, 2]):
    raise ValueError('Input inside a loading interval')
if len(sys.argv) == 2:
    # The last input requests the main dispatcher after the overlay returns.
    np.savetxt(root / 'keys.txt', np.r_[ref[starts, 1], 0], fmt='%d')
    sys.exit(0)
with np.load(root / 'frames.npz') as video:
    if not np.array_equal(video['ticks'], ref[:, 0]):
        raise ValueError('Incomplete map video')
    screens = video['frames'].reshape(-1, 2, 192, 256)
fields = 'counter step view button area playerArea spot phase phaseStep scriptStep playerX playerY targetX targetY scrollX scrollY nextScene rngLo rngHi'.split()
prev = None
for name in sys.argv[2:]:
    rows = np.loadtxt(name + '.txt', dtype=np.int64)
    actual = np.memmap(name + '.raw', mode='r', dtype='<u2').reshape(len(starts), 2, 192, 256)
    if rows.shape != (len(starts), len(fields)) or not np.array_equal(rows[:, 0], ref[starts, 2]):
        raise ValueError('Incomplete or shifted timeline')
    if prev is not None and (not np.array_equal(rows, prev[0]) or not np.array_equal(actual, prev[1])):
        raise ValueError('Host builds disagree')
    prev = rows, actual
    bad = rows != ref[starts, 2:]
    print(name, len(rows), 'updates, identical state', (~bad.any(axis=1)).sum())
    for i in np.flatnonzero(bad.any(axis=1))[:6]:
        print('counter', rows[i, 0], [fields[k] for k in np.flatnonzero(bad[i])])
    counts = np.array([(actual[i] != screens[t]).sum(axis=(1, 2)) for i, t in enumerate(starts)])
    print('Exact upper/lower', (counts == 0).sum(axis=0), 'pairs', (~counts.any(axis=1)).sum(),
          'pixels different', counts.sum(axis=0))
    for screen in range(2):
        bad = np.flatnonzero(counts[:, screen])
        if len(bad):
            i = bad[0]
            print('First difference screen', screen, 'counter', rows[i, 0],
                  'DS tick', ref[starts[i], 0], 'pixels', counts[i, screen])
