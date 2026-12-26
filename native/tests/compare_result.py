"""Report first-observation EUR differences without shifting the native timeline."""
from pathlib import Path
import re
import sys
import numpy as np


def compare(directory, log):
    text = log.read_text()
    rows = np.array([list(map(int, re.findall(r'\d+', s)))
                     for s in text.splitlines() if s.startswith('result ')], dtype=np.int64)
    if rows.shape != (2 * 16029, 11):
        raise ValueError(f'expected two complete result traces, got {rows.shape}')
    pc, wine = np.split(rows, 2)
    np.testing.assert_array_equal(pc, wine)
    np.testing.assert_array_equal(pc[:, 0], np.arange(30001, 46030))
    sent = np.loadtxt(directory / 'inputs.txt', dtype=np.int64)
    np.testing.assert_array_equal(sent[:, 0], sent[:, 3] + 1)
    np.testing.assert_array_equal(sent[102:, :2], pc[pc[:, 1] != 0, :2])
    ds = np.loadtxt(directory / 'states.txt', dtype=np.int64)
    ds = ds[np.unique(ds[:, 1], return_index=True)[1]]
    ds = ds[(ds[:, 1] > 30000) & (ds[:, 1] <= pc[-1, 0])]
    actual = pc[ds[:, 1] - 30001, 2:9]
    reference = ds[:, [3, 4, 5, 6, 8, 10, 11]]
    diff = reference != actual
    print('shared', len(ds), 'matching', (~diff.any(axis=1)).sum())
    for i, name in enumerate('turn phase selection active card LP0 LP1'.split()):
        indices = np.flatnonzero(diff[:, i])
        if len(indices):
            n = indices[0]
            print(name, len(indices), 'first', ds[n, 1], 'EUR/PC', reference[n, i], actual[n, i])
    returns = np.loadtxt(directory / 'return.txt', dtype=np.int64)
    changes = returns[np.r_[True, (np.diff(returns[:, [2, 3, 4, 5]], axis=0) != 0).any(axis=1)]]
    print('EUR clock, mode, step, result, duel step', changes[:, 1:6].tolist())
    print('native', [s for s in text.splitlines() if s.startswith(('map result ', 'resume 0 '))])


if __name__ == '__main__':
    compare(*map(Path, sys.argv[1:]))
