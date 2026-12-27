"""Real disk menu inputs from the private repaired recipe test device."""
import os
from pathlib import Path
import sys

import numpy as np

from opening_campaign import play

CASES = {
    16: ({850:1}, (1,4,1,0,40,0,0)),
    20: ({628:128,850:128,930:1}, (1,6,0,29,0,0,0)),
    18: ({592:128,628:128,850:128}, (1,5,0,95,31,53,11)),
}


def verify(rom, source, root):
    os.environ['GX_TEST_DECK'] = '1'
    original = source.read_bytes()
    root.mkdir()
    for mode, (actions, expected) in CASES.items():
        keys = {40:1,110:1,510:16,526:128,542:1,610:128,642:1,1180:2,1370:2,1480:2,**actions}
        out = root/str(mode)
        out.mkdir()
        (out/'input').write_text(''.join(f'{keys.get(i,0)}\n' for i in range(1600)))
        for target in ('host','win'):
            transitions = play(rom,out,target,keys,1600,source,frames=True)
            modes = [int(s.split()[5]) for s in transitions if s.startswith('transition ')]
            if modes != [6,mode,6] or (out/(target+'.bin')).read_bytes() != original:
                raise ValueError((target,mode,modes))
            states = read_states(out,target)
            if tuple(states[states[:,0]==1010][0,-7:]) != expected:
                raise ValueError((mode,'unexpected card page'))
            if target == 'host':
                host = states
            else:
                np.testing.assert_array_equal(host,states)
        print(mode,len(host),'identical menu states and unmodified test device')
    if source.read_bytes() != original:
        raise ValueError('source changed')


def read_states(out,target):
    lines = (out/(target+'.log')).read_text().splitlines()
    return np.array([list(map(int,line.split()[1:])) for line in lines if line.startswith('lists ')])


def compare(out,oracle):
    ds = np.loadtxt(oracle/'rows.txt',dtype=np.int64)
    for target in ('host','win'):
        if (out/(target+'.bin')).read_bytes() != (oracle/'device.bin').read_bytes():
            raise ValueError('different device')
        pc = read_states(out,target)
        ticks = pc[:,0]-1
        rows = ticks+7
        np.testing.assert_array_equal(ticks, ds[ds[:,2]==pc[0,1],0])
        np.testing.assert_array_equal(pc[pc[:,0]==1010,1:],ds[ds[:,0]==1009,2:])
        same = (pc[:,1:]==ds[rows,2:]).all(axis=1)

        def read(path):
            return np.memmap(path,dtype='<u2',mode='r',shape=(len(ds),2,192,256))[rows]

        diff = (read(out/(target+'.rgb555')) != read(oracle/'screens.bin')).sum(axis=(2,3))
        print(target,pc[0,1],'states',same.sum(),'/',len(ticks),'first',next(iter(ticks[~same]),None),
              'upper/lower',*(diff==0).sum(axis=0),'pairs',(diff==0).all(axis=1).sum(),
              'different pixels',*diff.sum(axis=0),
              'first pixels',next(iter(ticks[(diff!=0).any(axis=1)]),None))


if __name__ == '__main__':
    if sys.argv[1]=='compare':
        compare(*map(Path,sys.argv[2:]))
    else:
        verify(*(Path(v).resolve() for v in sys.argv[1:]))
