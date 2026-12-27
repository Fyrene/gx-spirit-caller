"""Use the newly saved card in an actual encounter through the title entry point."""
from pathlib import Path
import os
import sys

from deck_campaign import encounter
from opening_campaign import play


def inputs():
    keys = encounter()
    keys.update(dict.fromkeys((3140,3310,3360,3920,4130,4180,4530,4700,5080,5140,5260),1))
    keys.update(dict.fromkeys((3270,3290,4090,4110),32))
    keys.update(dict.fromkeys((4380,4410,4440,4470),16))
    keys.update({3810:2,4920:2,5530:128,5600:32,5650:1,5710:1,
                 6080:2,6140:16,6200:1,6400:1,6460:1,6520:1,7200:2,7260:16,7320:1})
    return keys


def check(log):
    rows = log.read_text().splitlines()
    for prefix in (
        'person 900 slot 2 kind 0 id 70 xy 296 408',
        'selection 5220 id 4828 area 11 index 3 action 3 slot 7 field 0 0 0 0 0 0 0 4828 ',
        'selection 5820 id 4358 area 11 index 1 action 4 slot 7 field 0 0 4358 0 0 0 0 4828 ',
        'selection 6620 id 4106 area 2 index 0 action 11 ',
        'cards 4400 field 4358/4106 battle 6 action 11 ',
        'cards 4700 field 4358/0 battle 10 action 11 ',
        'board 5400 tick 7620 pad 0 turn 1 side 0 phase 4 hand 4 LP 8000/8600 ',
    ):
        if not any(row.startswith(prefix) for row in rows):
            raise ValueError((log,prefix))
    return [s for s in rows if s.startswith(('selection ','board ','cards ','battle-deck '))]


def verify(rom, edition, out):
    os.environ['GX_TEST_DECK'] = '1'
    keys = inputs()
    out.mkdir()
    (out/'input').write_text(''.join(f'{keys.get(t,0)}\n' for t in range(7700)))
    traces = []
    for target, other in [('host','win'),('win','host')]:
        source = edition/(other+'.bin')
        image = source.read_bytes()
        play(rom,out,target,keys,7700,source)
        if source.read_bytes() != image or (out/(target+'.bin')).read_bytes() != image:
            raise ValueError('save changed during encounter')
        traces.append(check(out/(target+'.log')))
    if traces[0] != traces[1]:
        raise ValueError('different combat traces')
    print('Activated 4828, summoned 4358, attacked 4106 and reached Main Phase 2')


if __name__ == '__main__':
    verify(*(Path(v).resolve() for v in sys.argv[1:]))
