"""Private EUR replay after the third attack. Keep the first sample of every counter."""
from pathlib import Path
import sys
import numpy as np


def native(path):
    with path.open() as stream:
        return np.array([list(map(int, line.split()[1:])) for line in stream
                         if line.startswith("flip ")], dtype=np.int64)


def compare(directory, linux, wine):
    pc = native(linux)
    np.testing.assert_array_equal(pc, native(wine))
    np.testing.assert_array_equal(pc[:, 0], np.arange(15001, 30001))
    sent = np.loadtxt(directory / 'inputs.txt', dtype=np.int64)
    keys = np.loadtxt(Path(__file__).with_name('map-flip.txt'), dtype=np.int64)
    np.testing.assert_array_equal(sent[:, 0], sent[:, 3] + 1)
    np.testing.assert_array_equal(sent[64:, :2], keys)
    np.testing.assert_array_equal(pc[pc[:, -1] != 0][:, [0, -1]], keys[keys[:, 1] != 0])
    ds = np.loadtxt(directory / 'flip.txt', dtype=np.int64)
    ds = ds[np.unique(ds[:, 1], return_index=True)[1]]
    ds = ds[ds[:, 1] <= 30000]
    actual = pc[ds[:, 1] - 15001, :-1]
    diff = ds[:, 1:] != actual
    print('shared', len(ds), 'matching', (~diff.any(axis=1)).sum())
    for name, col in zip(('tick', 'self', 'active', 'target', 'face', 'other', 'other_face',
                          'own_grave', 'foe_grave', 'primary', 'secondary', 'head', 'link'),
                         diff.T, strict=True):
        if col.any():
            print(name, col.sum(), 'first', ds[np.flatnonzero(col)[0], 1])
    for update in (27400, 28700, 28900, 29400, 29600, 30000):
        observed = ds[ds[:, 1] == update, 1:]
        np.testing.assert_array_equal(observed, pc[update-15001:update-15000, :-1])
        print('matched', update, observed[0].tolist())


if __name__ == '__main__':
    compare(*map(Path, sys.argv[1:]))
