"""Independent EUR boot comparison. Only button masks reach the native process."""
from contextlib import chdir
from pathlib import Path
import os
import sys

import numpy as np

from deck_play import inputs
from mail_reference import capture
from opening_campaign import play


def route():
    # Release Down earlier on this route, aiming at the duelist at y=360.
    pads = inputs()
    return [0 if 893 <= t < 909 else pads.get(t,0) for t in range(4300)]


def controls(rows, pads):
    # F38 counts main-loop iterations. Several VBlanks may share an iteration.
    # Never override the host clock, random state or duelist positions.
    result = {}
    for (tick, frame, *_), pad in zip(rows[7:], pads, strict=True):
        if pad:
            if frame in result:
                raise ValueError(('ambiguous input time',tick))
            result[int(frame)] = pad
    return result


def report(log, pixels, oracle):
    lines = log.read_text().splitlines()
    for expected in ('transition 1 frame 1 mode 1 ', 'transition 488 frame 488 mode 2 ',
                     'transition 690 frame 690 mode 6 ', 'transition 1053 frame 1053 mode 4 ',
                     'person 1200 slot 1 kind 0 id 69 xy 360 232',
                     'person 1200 slot 2 kind 0 id 70 xy 296 360',
                     'transition 2064 frame 2064 mode 52 ',
                     'transition 2794 frame 2797 mode 52 stage 3 first 0'):
        if not any(line.startswith(expected) for line in lines):
            raise ValueError(expected)

    ds = np.loadtxt(oracle/'rows.txt',dtype=np.int64)
    for mode in (2,6,4,52):
        frame = ds[ds[:,2]==mode,1][0]
        if not any(s.startswith(f'transition {frame} frame {frame} mode {mode} ') for s in lines):
            raise ValueError(('scene',mode,frame))
    rng = np.loadtxt(oracle/'map-rng.txt',dtype=np.int64)
    _,frame,lo,hi = rng[rng[:,1]==1056][-1]
    if not any(s.startswith('map 1110 ') and f'rng {hi:08x}{lo:08x}' in s for s in lines):
        raise ValueError('different map generator state')
    radar = ds[ds[:,0]==1000][0]
    x,y,signal,slot = radar[5:9]
    if not any(s.startswith(f'map {radar[1]} ') and f'target {x}/{y} ' in s and
               f'signal {signal} slot {slot} ' in s for s in lines):
        raise ValueError('radar mismatch')

    logos = np.memmap(oracle/'logos.bin',dtype=[('frame','<u4'),('pair','<u2',(2,192,256))],mode='r')
    pc = np.memmap(pixels,'<u2','r').reshape(-1,2,192,256)
    equal = (pc[logos['frame']]==logos['pair']).all(axis=(2,3))
    print(log.name,'logo frames upper/lower',*equal.sum(0),'pairs',equal.all(1).sum(),'of',len(equal))
    # Compare only uniquely observed game frames. The overlay starts inside
    # pc_start_board, so title-run ticks and game frames then differ.
    frames = {}
    for row in ds[ds[:,2]==52]:
        frames[row[1]] = row if row[1] not in frames else None
    samples = []
    for line in lines:
        s = line.split()
        if s[0]=='transition' and s[6]=='stage' and s[7]=='3':
            delta = int(s[3])-int(s[1])
        if s[0]=='board':
            frame = int(s[3])+delta
            fields = list(map(int,[s[7],s[9],s[11],s[13],*s[15].split('/')]))
        if s[0]=='selection' and frames.get(frame) is not None:
            fields += [int(s[i]) for i in (3,5,7,9,11)] + list(map(int,s[13:]))
            samples.append((frame,np.array_equal(fields,frames[frame][3:25])))
    print('Combat samples',sum(ok for _,ok in samples),'of',len(samples),
          'first mismatch',next((f for f,ok in samples if not ok),None))
    if not samples:
        raise ValueError('no samples')


def run(rom, source, out):
    out.mkdir()
    oracle = out/'eur'
    pads = route()
    path = out/'input'
    path.write_text(''.join(f'{v}\n' for v in pads))
    with chdir(Path(__file__).resolve().parents[1]):
        capture(rom,source,path,oracle,deck_play=True)
    ds = np.loadtxt(oracle/'rows.txt',dtype=np.int64)
    keys = controls(ds,pads)
    count = int(ds[-1,1])+1
    os.environ.update(GX_TEST_DECK='1',GX_TEST_BOOT='1')
    for target in ('host','win'):
        play(rom,out,target,keys,count,source,frames=True)
        if source.read_bytes() != (out/(target+'.bin')).read_bytes():
            raise ValueError('unexpected save write')
        report(out/(target+'.log'),out/(target+'.rgb555'),oracle)


if __name__ == '__main__':
    run(*(Path(v).resolve() for v in sys.argv[1:]))
