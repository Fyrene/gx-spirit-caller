"""Compare field values and RGB555 at identical reported update numbers."""
from pathlib import Path
import sys
import numpy as np

fields = "clock turn phase kind active action id hand LP0 LP1 request type reply".split()


def native(file, limit):
    with file.open() as stream:
        rows = [list(map(int, row.split()[1:])) for row in stream if row.startswith('board ')]
    if [row[0] for row in rows] != list(range(1, limit + 1)):
        raise ValueError(f'incomplete native run {file}')
    return np.array(rows)


def compare(out, host, wine, host_prefix, wine_prefix, third=False, flip=False):
    third = third or flip
    limit = 30000 if flip else 15000 if third else 9600
    pc = native(host, limit)
    np.testing.assert_array_equal(pc, native(wine, limit))
    states = np.loadtxt(out / 'states.txt', dtype=int, ndmin=2)
    sent = np.loadtxt(out / 'inputs.txt', dtype=int, ndmin=2)
    if len(sent) != (102 if flip else 64 if third else 43) or not np.all(sent[:, 0] == sent[:, 3] + 1):
        raise ValueError('incomplete or missed input timing')
    if third:
        keys = np.loadtxt(Path(__file__).with_name('map-third.txt'), dtype=int)
        np.testing.assert_array_equal(sent[43:64, :2], keys)
    if flip:
        keys = np.loadtxt(Path(__file__).with_name('map-flip.txt'), dtype=int)
        np.testing.assert_array_equal(sent[64:, :2], keys)
    # Keep the first observed physical frame for each board counter.
    _, indices = np.unique(states[:, 1], return_index=True)
    ds = states[indices]
    ds = ds[(ds[:, 1] > 0) & (ds[:, 1] <= len(pc))]
    if not len(ds):
        raise ValueError('no shared updates')
    actual = pc[ds[:, 1] - 1]
    diff = ds[:, 2:] != actual[:, 1:]
    print('shared', len(ds), 'exact', (~diff.any(axis=1)).sum(),
          'excluding clock', (~diff[:, 1:].any(axis=1)).sum())
    # A physical DS frame can end inside a board update. Keep the
    # first sample above as the primary comparison. Report changes
    # within repeated counters separately without moving any inputs.
    if ds[0, 1] != 1:
        raise ValueError('missing first board update')
    np.testing.assert_array_equal(ds[0, 2:], actual[0, 1:])
    delta, counts = np.unique(ds[:, 2] - actual[:, 1], return_counts=True)
    print('EUR minus PC clock', dict(zip(delta.tolist(), counts.tolist())))
    _, last_indices = np.unique(states[::-1, 1], return_index=True)
    last = states[::-1][last_indices]
    last = last[(last[:, 1] > 0) & (last[:, 1] <= len(pc))]
    np.testing.assert_array_equal(ds[:, 1], last[:, 1])
    changed = (ds[:, 3:] != last[:, 3:]).any(axis=1)
    print('gameplay changes within a counter', changed.sum())
    if changed.any():
        i = np.flatnonzero(changed)[0]
        print('first split counter', ds[i, 1], 'physical ticks', ds[i, 0], last[i, 0],
              'phase first/last/PC', ds[i, 4], last[i, 4], actual[i, 3])
    for col, name in enumerate(fields):
        found = np.flatnonzero(diff[:, col])
        if len(found):
            i = found[0]
            print(name, len(found), 'first', ds[i, 1], 'EUR/PC', ds[i, col + 2], actual[i, col + 1])
    for update in (8414, 8689, 9035, 9123):
        sample = ds[ds[:, 1] == update, 3:]
        np.testing.assert_array_equal(sample, pc[update-1:update, 2:])
    if third:
        # First attack target of turn 8, discard prompt, AI recovery,
        # then player control. Include the main-loop clock here.
        for update in (12301, 13608, 14337, 15000):
            sample = ds[ds[:, 1] == update, 2:]
            np.testing.assert_array_equal(sample, pc[update-1:update, 1:])
    samples = 0
    for i, (t, update, *_) in enumerate(ds):
        path = out / f'{update}-{t}.npy'
        if not path.exists():
            continue
        samples += 1
        ref = np.load(path).reshape(2, 192, 256)
        a, b = [np.fromfile(f'{p}-{update}.raw', '<u2').reshape(ref.shape)
                for p in (host_prefix, wine_prefix)]
        np.testing.assert_array_equal(a, b)
        print('pixels', update, (ref != a).sum(axis=(1, 2)), 'state differences', diff[i].sum())
    if samples != (23 if flip else 17 if third else 11):
        raise ValueError('incomplete display samples')


if __name__ == '__main__':
    option = sys.argv[6:]
    if len(sys.argv) < 6 or option not in ([], ['--third'], ['--flip']):
        raise SystemExit('compare_dice.py EUR HOST WINE HOST_PREFIX WINE_PREFIX [--third|--flip]')
    compare(*map(Path, sys.argv[1:6]), third=option == ['--third'], flip=option == ['--flip'])
