"""EUR PDA duelist list, using the test device from puzzle_save.py."""
import os
from pathlib import Path
import sys
import numpy as np
from opening_campaign import play


def rows(path):
    return [s for s in map(str.split, path.read_text().splitlines()) if s[0] == 'pda']


def run(rom, source, out):
    original = source.read_bytes()
    out.mkdir()
    os.environ['GX_TEST_PDA'] = '1'
    keys = {40:1, 110:1, 510:16, 526:128, 542:32, 558:1, 691:1, 870:256, 871:256,
            900:1, 930:1, 970:2, 1000:2}
    (out/'input').write_text(''.join(f'{keys.get(i,0)}\n' for i in range(1050)))
    for target in ('host','win'):
        transitions = play(rom, out, target, keys, 1050, source, frames=target=='host')
        if not any(s.startswith('transition 1018 frame 1025 mode 6 ') for s in transitions):
            raise ValueError('return to dorm')
        if source.read_bytes() != original or (out/(target+'.bin')).read_bytes() != original:
            raise ValueError('unexpected save')
    host = rows(out/'host.log')
    if host != rows(out/'win.log') or [int(s[1]) for s in host] != list(range(754,1019)):
        raise ValueError('PDA state or screen mismatch')
    states = {int(s[1]): s[2:] for s in host}
    if states[850][:10] != '1 1 1 0 69 80 0 2 0 0'.split():
        raise ValueError('first record or portrait')
    if not (states[870][-2] == states[873][-2] != states[871][-2] == states[872][-2]):
        raise ValueError('hide text while R is held')
    if states[901][3] != '1' or states[931][3:9] != '1 69 80 0 2 0'.split() or states[971][3] != '0':
        raise ValueError('Go must remain unavailable for this record')
    print('PDA record, R, disabled Go and return passed on both targets')


def compare(out, oracle):
    ds = np.loadtxt(oracle/'rows.txt', dtype=np.int64)
    host = rows(out/'host.log')
    tick = np.array([int(s[1])-1 for s in host])
    np.testing.assert_array_equal(tick,ds[ds[:,2]==50,0])
    states = np.array([list(map(int,s[2:12])) for s in host])
    same = np.all(ds[tick+7,3:] == states, axis=1)
    def read(path):
        return np.memmap(path, dtype='<u2', mode='r', shape=(1057,2,192,256))[tick+7]
    diff = (read(out/'host.rgb555') != read(oracle/'screens.bin')).sum(axis=(2,3))
    print(len(tick), 'ticks, states', same.sum(), 'screens', *(diff==0).sum(axis=0),
          'pairs', (diff==0).all(axis=1).sum())
    # The overlay RAM still belongs to the room at scene request. The
    # loader only publishes initialized list fields at step 1.
    valid = ds[tick+7,3] == 1
    print('initialized DS list', same[valid].sum(), 'of', valid.sum(),
          'first state difference', next(iter(tick[valid & ~same]),None),
          'first pixel difference', next(iter(tick[diff.any(axis=1)]),None))
    if same.sum() < 234 or np.any((diff == 0).sum(axis=0) < [235,135]) or (diff==0).all(axis=1).sum() < 135:
        raise ValueError('PDA regression')


if __name__ == '__main__':
    if sys.argv[1] == 'compare':
        compare(*map(Path, sys.argv[2:]))
    else:
        run(Path(sys.argv[1]).resolve(), Path(sys.argv[2]).resolve(), Path(sys.argv[3]))
