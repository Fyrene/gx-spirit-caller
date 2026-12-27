"""Replay a purchase-save copy from the title through deck editing and a fresh duel."""
from collections import Counter
from pathlib import Path
import os
import struct
import sys
import numpy as np
from opening_campaign import play
from shop_campaign import saved_generation


def edit():
    return {40:1, 110:1, 510:16, 526:128, 542:1, 642:1, 950:512, 990:128,
            1020:128, 1050:128, 1080:128, 1120:1, 1200:1, 1320:2, 1440:1,
            1620:2, 1692:32, 1712:128, 1732:1, 1824:1, 1900:1, 1980:1,
            2040:1, 2110:1, 2200:1}


def encounter():
    keys = {40:1, 110:1, 510:16, 540:1, 1000:1, 1010:1}
    keys.update(dict.fromkeys(range(800,822),16))
    keys.update(dict.fromkeys(range(855,909),128))
    keys.update(dict.fromkeys(range(1320,2600,90),1))
    return keys


def check_deck(source, device):
    previous = saved_generation(source, source, 2)
    current = saved_generation(source, device, 3)
    def main(data, count):
        if struct.unpack_from('<3I',data,0xb1c) != (count,0,0):
            raise ValueError('unexpected deck sizes')
        return Counter(struct.unpack_from(f'<{count}H',data,0xb28))
    wanted = main(previous,40) + Counter([4828])
    if wanted != main(current,41) or previous[0xc74:0xc74+730] != current[0xc74:0xc74+730]:
        raise ValueError('deck or owned card counts')
    return wanted


def verify(rom, source, out):
    out.mkdir()
    original = source.read_bytes()
    os.environ['GX_TEST_DECK'] = '1'
    keys = edit()
    (out/'input').write_text(''.join(f'{keys.get(t,0)}\n' for t in range(2500)))
    for target, other in [('host','win'),('win','host')]:
        play(rom,out,target,keys,2500,source,frames=True)
        log = (out/(target+'.log')).read_text()
        for text in ('transition 704 frame 711 mode 10 ', 'transition 1460 frame 1467 mode 6 ',
                     'tick 1950 mode 6 step 2 result 2 pc 29', 'tick 1969 mode 6 step 2 result 2 pc 30'):
            if text not in log:
                raise ValueError(text)
        path = out/(target+'.bin')
        device = path.read_bytes()
        wanted = check_deck(original,device)
        reload = out/('reload-'+other)
        reload.mkdir()
        play(rom,reload,other,encounter(),3500,path)
        lines = (reload/(other+'.log')).read_text().splitlines()
        snapshots = {int(s[1]):list(map(int,s[2:])) for s in map(str.split,lines)
                     if s[0]=='battle-deck'}
        for t, count in [(1,41),(300,36),(1200,36)]:
            if snapshots[t][0] != count or Counter(snapshots[t][1:]) != wanted:
                raise ValueError(f'shuffled deck or hand at {t}')
        if 4828 not in snapshots[300][-5:] or not any(
                s.startswith('board 1200 tick 3420 pad 0 turn 1 side 0 ') for s in lines):
            raise ValueError('opening draw or player turn')
        if original != source.read_bytes() or device != path.read_bytes() or (
                device != (reload/(other+'.bin')).read_bytes()):
            raise ValueError('unexpected write')
        print(target, 'added 4828 and saved,',other,'drew 4828 and reached turn 1')
    if (out/'host.bin').read_bytes() != (out/'win.bin').read_bytes():
        raise ValueError('native saves differ')


def compare(out, oracle):
    ds = np.loadtxt(oracle/'rows.txt',dtype=np.int64)
    device = (oracle/'device.bin').read_bytes()
    for target in ['host','win']:
        if device != (out/(target+'.bin')).read_bytes():
            raise ValueError(f'{target} backup differs from EUR')
        rows = [list(map(int,s[1:15])) for s in map(str.split,
                (out/(target+'.log')).read_text().splitlines()) if s[0]=='deck']
        pc = np.array(rows)
        ticks = pc[:,0]-1
        np.testing.assert_array_equal(ticks, ds[ds[:,2]==10,0])
        state = ds[ticks+7,3:]
        initialized = state[:,0]==4
        same = (state==pc[:,1:]).all(axis=1)
        def read(path):
            return np.memmap(path,dtype='<u2',mode='r',shape=(len(ds),2,192,256))[ticks+7]
        diff = (read(out/(target+'.rgb555')) != read(oracle/'screens.bin')).sum(axis=(2,3))
        print(target,'EUR backup exact. Card-page states',same[initialized].sum(),'/',initialized.sum(),
              'first mismatch',next(iter(ticks[initialized & ~same]),None),
              'upper/lower',*(diff==0).sum(axis=0),'pairs',(diff==0).all(axis=1).sum(),'/',len(ticks),
              'different pixels',*diff.sum(axis=0),
              'first pixels',next(iter(ticks[(diff!=0).any(axis=1)]),None))


if __name__ == '__main__':
    if sys.argv[1]=='compare':
        compare(*map(Path,sys.argv[2:]))
    else:
        verify(*(Path(v).resolve() for v in sys.argv[1:]))
