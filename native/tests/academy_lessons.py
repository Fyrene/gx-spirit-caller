"""Fixed EUR inputs. Use the disposable post-duel device from opening_campaign."""
import os
from pathlib import Path
import sys

import numpy as np
from opening_campaign import play
from shop_campaign import route


def cases():
    start = {i: k for i, k in route(False).items() if i < 5753}
    start[5025] = 128
    yield 'lesson', 6700, {**start, 5800:1, 5840:128, 5880:1, 5940:128, 5980:1,
                           6130:2, 6240:2, 6360:2}
    start[5670] = 128
    yield 'cancel', 6700, {**start, 5800:1, 5840:128, 5880:1, 5980:2, 6100:2, 6200:2}
    yield 'puzzle', 8500, {**start, 5850:1, 5900:128, 5950:1, 6100:1, 6490:1, 6560:2,
                           6620:2, 6690:32, 6750:1, 6820:1, 6900:1, 7030:1, 7150:1,
                           7260:1, 7420:1, 7600:1, 7720:1, 8200:2}


def verify(name, log):
    lines = log.read_text().splitlines()
    pages = {int(s[1]): s[2:9] for s in map(str.split, lines) if s[0] == 'lesson'}
    if name == 'lesson':
        if pages[6013] != '26 5 2 2 0 9 0'.split() or pages[6163][1] != '2':
            raise ValueError('tutorial text and return')
        back = 6262
    elif name == 'cancel':
        if pages[5954][1] != '5' or pages[6013][1] != '2' or any(
                s.startswith(('board ', 'puzzle ')) for s in lines):
            raise ValueError('cancel puzzle before starting')
        back = 6122
    else:
        if pages[6024][1] != '5' or pages[6117][4:6] != ['2','1'] or pages[7500][1] != '2':
            raise ValueError('puzzle confirmation and return')
        for prefix in ('transition 6139 frame 6149 mode 28 stage 3 first 0',
                       'board 200 tick 6339 pad 0 turn 9 side 0 phase 1 hand 2 LP 1500/1400',
                       'cards 200 field 0/4007 battle 0 action 0 hand 6783 5162',
                       'board 700 tick 6839 pad 0 turn 9 side 0 phase 5',
                       'puzzle 2 result 2 played 00000004 solved 00000000', 'campaign 7410 mode 28'):
            if not any(s.startswith(prefix) for s in lines):
                raise ValueError(prefix)
        back = 8222
    if not any(s.startswith(f'transition {back} ') and ' mode 8 ' in s for s in lines):
        raise ValueError('return to Academy')
    return [s for s in lines if s.startswith(('lesson ', 'puzzle ', 'transition ', 'board ',
                                               'cards ', 'campaign ', 'backup '))]


def run(rom, source, out):
    before = source.read_bytes()
    os.environ['GX_TEST_LESSONS'] = '1'
    out.mkdir()
    for name, count, keys in cases():
        folder = out/name
        folder.mkdir()
        (folder/'input').write_text(''.join(f'{keys.get(i, 0)}\n' for i in range(count)))
        records = []
        for target in ('host', 'win'):
            play(rom, folder, target, keys, count, source)
            records.append(verify(name, folder/(target+'.log')))
            if (folder/(target+'.bin')).read_bytes() != before or source.read_bytes() != before:
                raise ValueError('unexpected device write')
        if records[0] != records[1]:
            raise ValueError(name + ' Linux/Wine divergence')
        print(name, count, 'inputs, Linux/Wine logs agree, backup unchanged', flush=True)


def compare(log, oracle):
    # The visible frame is sampled before processing each button. DS rows
    # describe the end of the previous iteration. No frame search.
    rows = np.loadtxt(oracle/'rows.txt', dtype=np.int64)
    if not np.array_equal(rows[:,0], np.arange(-7, len(rows)-7)):
        raise ValueError('non-contiguous oracle')
    if tuple(rows[6139+7, 2:6]) != (28, 0, 0, 3) or tuple(
            rows[6400+7, 6:]) != (9, 1, 1500, 1400, 2):
        raise ValueError('wrong puzzle reference')
    screens = np.memmap(oracle/'screens.bin', dtype='<u2', mode='r').reshape(-1, 2, 49152)
    if len(screens) != len(rows)-5507:
        raise ValueError('missing screen pairs')
    states = {}
    for line in log.read_text().splitlines():
        s = line.split()
        if s[0] == 'lesson':
            states[int(s[1])-1] = int(s[3]), [int(h,16) for h in s[-2:]]
    ticks = np.arange(5752, 6139)
    hashes = np.full((len(ticks),2),2166136261,dtype=np.uint32)
    frames = screens[ticks-5500]
    for k in range(49152):
        hashes ^= frames[:,:,k]
        hashes *= 16777619
    match = hashes == np.array([states[t][1] for t in ticks])
    pages = rows[ticks+7,4] == [states[t][0] for t in ticks]
    print(len(ticks), 'pre-duel ticks, page matches', pages.sum(), 'screen hashes',
          *match.sum(axis=0), 'pairs', match.all(axis=1).sum())
    for label, equal in [('page',pages), ('screens',match.all(axis=1))]:
        print('first difference', label, next(iter(ticks[~equal]), None))
    print('DS return', next(t for t in range(6400,len(rows)-7) if not rows[t+7,5]))


if __name__ == '__main__':
    if sys.argv[1] == 'compare':
        compare(Path(sys.argv[2]), Path(sys.argv[3]))
    else:
        run(Path(sys.argv[1]).resolve(), Path(sys.argv[2]).resolve(), Path(sys.argv[3]))
