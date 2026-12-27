"""Real controller replay of the chapter 3/3 night save, day three, opponent 69."""
from pathlib import Path
import os
import sys

import numpy as np
from boot_encounter import controls
from opening_campaign import play


def route():
    keys = {40: 1, 110: 1, 510: 16, 526: 16, 542: 1, 616: 128, 645: 1}
    keys.update(dict.fromkeys(range(740, 1350, 90), 1))
    keys.update({1900: 16, 1930: 1})
    keys.update(dict.fromkeys(range(2150, 3100, 72), 1))
    keys.update({3300: 2, 3490: 2, 3670: 32, 3720: 1, 3740: 1})
    keys.update(dict.fromkeys(range(4000, 4039), 96))
    keys.update(dict.fromkeys(range(4039, 4066), 64))
    keys.update({4120: 1, 4140: 1})
    keys.update(dict.fromkeys((4390, 4470, 4550, 4675, 4755, 4835, 4915, 4995, 5075, 5155, 5235), 1))
    # Draw, select the leftmost card, set it, end the turn, confirm FLIP.
    keys.update({6413: 1, 6733: 32, 6763: 32, 6793: 32, 6843: 1, 6903: 128,
                 6943: 1, 7133: 1, 7413: 2, 7473: 16, 7523: 16, 7593: 1,
                 7743: 1, 8723: 1, 8793: 1})
    return [keys.get(i, 0) for i in range(9500)]


def compare(log, ds):
    # Compare only counters having a unique EUR observation.
    frames = {}
    for row in ds[ds[:, 2] == 52]:
        frames[row[1]] = row if row[1] not in frames else None
    seen = {}
    for line in log.read_text().splitlines():
        s = line.split()
        if s[0] == 'command':
            enemy = int(s[25])
        if s[0] == 'board':
            frame = int(s[3])
            fields = list(map(int, [s[7], s[9], s[11], s[13], *s[15].split('/')]))
        if s[0] == 'selection':
            fields += [int(s[i]) for i in (3, 5, 7, 9, 11)] + list(map(int, s[13:]))
            seen[frame] = fields + [enemy]
    compared = [f for f in seen if frames.get(f) is not None]
    diffs = [f for f in compared if not np.array_equal(seen[f], frames[f][3:26])]
    print(log.name, len(compared)-len(diffs), '/', len(compared), 'first differences', diffs[:8])
    # The attacking monster remains after battle, then is selected and destroyed.
    for f, pair in ((7233, (4507, 5040)), (8427, (4507, 4058)), (8835, (0, 4058)),
                    (9071, (0, 4058)), (9179, (0, 0)), (9454, (0, 0))):
        rows = ds[ds[:, 1] == f]
        if (seen[f][13], seen[f][-1]) != pair or not len(rows) or not (rows[:, [16, 25]] == pair).all():
            raise ValueError(('battle state', f))
    if seen[7233][6:10] != [4507, 11, 0, 6] or seen[9071][6:10] != [4058, 2, 0, 11]:
        raise ValueError('set or target mismatch')
    # Report every difference, including known one-frame leads. Fail on new ones.
    known = {6112, 6391, 8834, 9329}
    if len(compared) < 3627 or set(diffs) - known:
        raise ValueError('EUR coverage or combat regression')
    for f in diffs:
        columns = {i for i, (a, b) in enumerate(zip(seen[f], frames[f][3:26])) if a != b}
        expected = {6112: {6, 7, 8, 9}, 6391: {6, 8, 9}, 8834: {13}, 9329: {6, 7, 8, 9}}[f]
        if columns != expected or any(seen[f][i] != seen[f+1][i] or
                                      seen[f-1][i] != frames[f][i+3] for i in columns):
            raise ValueError(('changed one-frame difference', f))


def verify(out, source):
    ds = np.loadtxt(out/'eur/rows.txt', dtype=np.int64)
    if route() != list(map(int, (out/'input').read_text().split())):
        raise ValueError('different input')
    original = source.read_bytes()
    logs = []
    for name in ('host', 'win'):
        log = out/(name+'.log')
        compare(log, ds)
        logs.append(log.read_text())
        if (out/(name+'.bin')).read_bytes() != original:
            raise ValueError('unexpected save')
    if logs[0] != logs[1] or (out/'eur/device.bin').read_bytes() != original:
        raise ValueError('trace or EUR device changed')


def run(rom, source, out):
    from contextlib import chdir
    from mail_reference import capture
    out.mkdir()
    path = out/'input'
    path.write_text(''.join(f'{v}\n' for v in route()))
    with chdir(Path(__file__).resolve().parents[1]):
        capture(rom, source, path, out/'eur', deck_play=True)
    ds = np.loadtxt(out/'eur/rows.txt', dtype=np.int64)
    keys = controls(ds, route())
    os.environ.update(GX_TEST_BOOT='1', GX_TEST_DECK='1', GX_TEST_COMMANDS='1', GX_TEST_SCHEDULE='1')
    for target in ('host', 'win'):
        play(rom, out, target, keys, int(ds[-1, 1])+1, source)
    verify(out, source)


if __name__ == '__main__':
    if sys.argv[1] == '--verify':
        verify(Path(sys.argv[2]), Path(sys.argv[3]))
    else:
        run(*(Path(v).resolve() for v in sys.argv[1:]))
