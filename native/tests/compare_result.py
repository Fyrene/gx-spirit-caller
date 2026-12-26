"""Report first-observation EUR differences without shifting the native timeline."""
from pathlib import Path
import re
import sys
import numpy as np


def compare_samples(directory, text, pc, pulses):
    raw = np.array([list(map(int, s.split()[1:])) for s in text.splitlines()
                    if s.startswith('sample ')], dtype=np.int64)
    if raw.shape != (2 * len(pc), 9):
        raise ValueError(f'incomplete native key traces {raw.shape}')
    host, wine = np.split(raw, 2)
    np.testing.assert_array_equal(host, wine)
    np.testing.assert_array_equal(host[:, 0], pc[:, 0])
    np.testing.assert_array_equal(host[:, 3], pc[:, 1])
    samples = np.loadtxt(directory / 'keys.txt', dtype=np.int64)
    np.testing.assert_array_equal(np.diff(samples[:, 0]), 1)
    # End-of-frame RAM reads may miss a short-lived internal edge.
    # Retain physical tick and game counter independently.
    for update, key, physical, _ in pulses:
        nearby = samples[np.abs(samples[:, 0] - physical) <= 2]
        same = nearby[nearby[:, 0] == physical]
        if len(same) != 1:
            raise ValueError(f'missing physical tick {physical}')
        if same[0, 4] != key or same[0, 5] != key or 40000 <= update <= 40180:
            print('input', update, key, 'physical', physical, 'EUR counter/current/pressed',
                  nearby[:, [1, 4, 5]].tolist(), 'PC', host[update - 30001, 3:5].tolist())


def compare_display(directory, host, wine):
    with np.load(directory / 'return.npz') as video:
        clocks = video['clocks']
        np.testing.assert_array_equal(clocks, np.arange(90155, 90275))
        expected = video['pixels'].reshape(120, 2, 192, 256)
    a, b = [np.fromfile(path, '<u2').reshape(expected.shape) for path in (host, wine)]
    np.testing.assert_array_equal(a, b)
    errors = (a != expected).sum(axis=(2, 3))
    print('return exact upper/lower', (errors == 0).sum(axis=0),
          'pairs', (~errors.any(axis=1)).sum(), 'different pixels', errors.sum(axis=0))
    for engine in range(2):
        bad = np.flatnonzero(errors[:, engine])
        if len(bad):
            i = bad[0]
            print('first difference', engine, clocks[i], errors[i, engine])


    # Baseline from the first observed physical frame per clock.
    np.testing.assert_array_equal(a[0], expected[0])
    if (((errors == 0).sum(axis=0) < [113, 118]).any() or
            (~errors.any(axis=1)).sum() < 112 or
            (errors.sum(axis=0) > [46761, 30117]).any()):
        raise ValueError('return display regression')


def compare(directory, log, host=None, wine=None):
    text = log.read_text()
    rows = np.array([list(map(int, re.findall(r'\d+', s)))
                     for s in text.splitlines() if s.startswith('result ')], dtype=np.int64)
    if rows.shape != (2 * 16029, 11):
        raise ValueError(f'expected two complete result traces, got {rows.shape}')
    pc, windows = np.split(rows, 2)
    np.testing.assert_array_equal(pc, windows)
    np.testing.assert_array_equal(pc[:, 0], np.arange(30001, 46030))
    sent = np.loadtxt(directory / 'inputs.txt', dtype=np.int64)
    np.testing.assert_array_equal(sent[:, 0], sent[:, 3] + 1)
    requested = sent[102:, :2]
    if (directory / 'holds.txt').exists():
        extra = np.loadtxt(directory / 'holds.txt', dtype=np.int64)
        expected = np.repeat(sent[102:, :3], 2, axis=0)
        expected[:, [0, 2]] += np.tile([1, 2], len(requested))[:, None]
        np.testing.assert_array_equal(extra, expected)
        requested = np.vstack((requested, extra[:, :2]))
        requested = requested[requested[:, 0].argsort()]
    np.testing.assert_array_equal(requested, pc[pc[:, 1] != 0, :2])
    compare_samples(directory, text, pc, sent[102:])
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
    snapshots = np.array([list(map(int, s.split()[1:])) for s in text.splitlines()
                          if s.startswith('transition ')], dtype=np.int64)
    if snapshots.shape != (12, 10):
        raise ValueError(f'incomplete transition snapshots {snapshots.shape}')
    first, second = np.split(snapshots, 2)
    np.testing.assert_array_equal(first, second)
    if (directory / 'holds.txt').exists():
        # First physical sample at each shared clock. Do not select by state.
        reference = returns[np.unique(returns[:, 1], return_index=True)[1]]
        actual = reference[np.isin(reference[:, 1], first[:, 0])]
        np.testing.assert_array_equal(actual[:, [1, 2, 3, 4, 5, 6, 7, 9, 10, 11]], first)
        finished = returns[returns[:, 12] == 3]
        np.testing.assert_equal(finished[0, 13], pc[-1, 0])
        print('EUR result and map return match at', first[:, 0].tolist())
    if host or wine:
        if not host or not wine or not (directory / 'holds.txt').exists():
            raise ValueError('return images require both native files and the held-input run')
        compare_display(directory, host, wine)


if __name__ == '__main__':
    compare(*map(Path, sys.argv[1:]))
