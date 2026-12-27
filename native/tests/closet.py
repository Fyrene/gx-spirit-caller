"""Exercise the closet with the device from puzzle_save.py and an independent EUR replay."""
import os
from pathlib import Path
import sys
import numpy as np
from opening_campaign import play
from shop_campaign import saved_generation


def rows(path):
    return [s for s in map(str.split, path.read_text().splitlines()) if s[0] == 'closet']


def run(rom, source, out):
    original = source.read_bytes()
    out.mkdir()
    os.environ['GX_TEST_PDA'] = '1'
    keys = {40:1, 110:1, 510:16, 526:64, 542:1, 670:1, 760:2, 830:16, 860:1,
            920:2, 980:16, 1010:1, 1070:16, 1110:1, 1200:128, 1260:2, 1350:2}
    (out/'input').write_text(''.join(f'{keys.get(i,0)}\n' for i in range(1750)))
    for target in ('host','win'):
        transitions = play(rom, out, target, keys, 1750, source, frames=True)
        if not any(s.startswith('transition 1368 frame 1375 mode 6 ') for s in transitions):
            raise ValueError('return to dorm')
        if source.read_bytes() != original or (out/(target+'.bin')).read_bytes() != original:
            raise ValueError('unexpected save')
    host = rows(out/'host.log')
    if host != rows(out/'win.log') or [int(s[1]) for s in host] != list(range(589,1369)):
        raise ValueError('closet trace mismatch')
    states = {int(s[1]): list(map(int,s[2:16])) for s in host}
    for tick, kind, count in ((690,0,1),(880,1,1),(1150,3,5)):
        if states[tick][2:8] != [1,kind,0,1,kind,count]:
            raise ValueError(f'wrong choice list at {tick}')
    if states[1011][2:4] != [0,2] or states[1011][12]:
        raise ValueError('no spirit available')
    if [states[t][-1] for t in (1150,1201,1263,1368)] != [41,42,41,41]:
        raise ValueError('preview or undo title')
    print('clothes, disk, unavailable spirit, preview, undo, exit passed on both targets')


def compare(out, oracle):
    ds = np.loadtxt(oracle/'rows.txt', dtype=np.int64)
    host = rows(out/'host.log')
    tick = np.array([int(s[1])-1 for s in host])
    np.testing.assert_array_equal(tick,ds[ds[:,2]==48,0])
    states = np.array([list(map(int,s[2:16]))+[int(s[16],16)] for s in host])
    same = np.all(ds[tick+7,3:] == states, axis=1)
    valid = ds[tick+7,3] == 1
    def read(path):
        return np.memmap(path, dtype='<u2', mode='r', shape=(1757,2,192,256))[tick+7]
    pc = read(out/'host.rgb555')
    np.testing.assert_array_equal(pc,read(out/'win.rgb555'))
    diff = (pc != read(oracle/'screens.bin')).sum(axis=(2,3))
    print(len(tick), 'ticks, screens', *(diff==0).sum(axis=0),
          'pairs', (diff==0).all(axis=1).sum())
    print('initialized DS states', same[valid].sum(), 'of', valid.sum(),
          'first state difference', next(iter(tick[valid & ~same]),None),
          'first pixel difference', next(iter(tick[diff.any(axis=1)]),None))
    if same[valid].sum() < 729 or np.any((diff==0).sum(axis=0) < [721,362]) or (diff==0).all(axis=1).sum() < 347:
        raise ValueError('closet regression')


def save(rom, source, out):
    original = source.read_bytes()
    out.mkdir()
    os.environ['GX_TEST_PDA'] = '1'
    start = {40:1, 110:1, 510:16, 526:64, 542:1}
    keys = {**start, 670:16, 700:16, 730:16, 760:1, 820:128, 870:1, 910:1,
            980:2, 1250:32, 1270:1, 1362:1, 1438:1, 1518:1, 1578:1, 1648:1, 1738:1}
    (out/'input').write_text(''.join(f'{keys.get(i,0)}\n' for i in range(2000)))
    for target, other in [('host','win'),('win','host')]:
        play(rom, out, target, keys, 2000, source)
        log = (out/(target+'.log')).read_text()
        for prefix in ('transition 998 frame 1005 mode 6 ', 'tick 1488 mode 6 step 2 result 3 pc 29',
                       'tick 1507 mode 6 step 2 result 3 pc 30'):
            if prefix not in log:
                raise ValueError(prefix)
        folder = out/('reload-'+other)
        folder.mkdir()
        device = (out/(target+'.bin')).resolve()
        saved = device.read_bytes()
        play(rom, folder, other, start, 700, device)
        if (folder/(other+'.bin')).read_bytes()!=saved or device.read_bytes()!=saved:
            raise ValueError('unexpected write on second visit')
        entry = next(s for s in rows(folder/(other+'.log')) if s[1]=='660')
        if entry[-2:] != ['42','54008442']:
            raise ValueError('title not retained')
    if source.read_bytes()!=original or saved != (out/'host.bin').read_bytes():
        raise ValueError('changed source or different native saves')
    image = saved_generation(original, saved, 3)
    if int.from_bytes(image[0xa64:0xa68],'little') != 0x54008442:
        raise ValueError('saved appearance')
    print('title saved and cross-loaded')


def compare_save(source, out, oracle):
    original = source.read_bytes()
    pc = saved_generation(original, (out/'host.bin').read_bytes(), 3)
    ds = saved_generation(original, (oracle/'device.bin').read_bytes(), 3)
    if pc[4:] != ds[4:] or int.from_bytes(pc[0xa64:0xa68],'little') != 0x54008442:
        raise ValueError('closet save mismatch outside play time')
    print('title saved and cross-loaded, play time delta',
          int.from_bytes(pc[:4],'little') - int.from_bytes(ds[:4],'little'))


if __name__ == '__main__':
    if sys.argv[1] == 'compare':
        compare(*map(Path, sys.argv[2:]))
    elif sys.argv[1] == 'save':
        save(*(Path(p).resolve() for p in sys.argv[2:]))
    elif sys.argv[1] == 'compare-save':
        compare_save(*map(Path, sys.argv[2:]))
    else:
        run(Path(sys.argv[1]).resolve(), Path(sys.argv[2]).resolve(), Path(sys.argv[3]))
