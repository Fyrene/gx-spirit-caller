"""Replay ordinary EUR controller inputs on copies of campaign devices, then cross-load."""
import argparse
import os
from pathlib import Path
import struct

import academy_lessons
from opening_campaign import CASES, play
import puzzle_save
from shop_campaign import saved_generation


def academy():
    lesson, cancel, _ = academy_lessons.cases()
    yield cancel
    loss = puzzle_save.inputs()
    yield 'loss', 11332, loss
    # Return from the lesson at 6262 instead of 8222, then take the same route.
    yield 'read', 9372, {**{t:k for t,k in lesson[2].items() if t <= 6240},
                         **{t-1960:k for t,k in loss.items() if t > 8200}}
    # Puzzle 2: fuse two, decline extra materials, exchange monsters, attack.
    win = {t:k for t,k in loss.items() if t < 6490}
    win.update(dict.fromkeys((6490,6680,6750,6950,7100,7300,7450,7600,7860,8450,
                              9200,9400,9700,9900,10050,10720,10900,11000,11200,
                              11300,11500,11800,12200,12400), 1))
    win.update({6600:32,7750:128,7800:32,8850:2,8900:2,8990:128,9100:128,10500:2,10600:16})
    win.update({t+5600:k for t,k in loss.items() if t >= 8200})
    yield 'victory', 16932, win


def closet():
    enter = {40:1,110:1,510:16,526:64,542:1,670:16,740:16,810:1,900:16,960:16}
    save = {1580:32,1600:1,1692:1,1768:1,1848:1,1908:1,1978:1,2068:1}
    yield 'spirit12', 2200, {**enter,1040:1,1130:1,1210:1,1310:2,**save}, 21
    yield 'title9', 2500, {**enter,1010:16,1080:1,**dict.fromkeys(range(1160,1361,40),64),
                           1440:1,1520:1,1610:2,**{t+300:k for t,k in save.items()}}, 66


def check_closet(name, log, image):
    spirit = name == 'spirit12'
    tick = 1290 if spirit else 1590
    data = log.read_text().splitlines()
    row = next(s.split() for s in data if s.startswith(f'closet {tick} '))
    require(row[14:16] == (['12','41'] if spirit else ['0','9']), row)
    require(f'transition {tick+38} frame {tick+45} mode 6 stage 0 first 0' in data, log)
    require(f'tick {tick+547} mode 6 step 2 result 3 pc 30' in data, log)
    looks, items, titles, _, spirits, new = struct.unpack_from('<6I', image, 0xa64)
    require(looks == (0x52c08442 if spirit else 0x12008442), name)
    require(items == 0x10001 and spirits == 0x800 and new == 0, name)
    if not spirit:
        require(titles & 0x100, name)


def require(condition, detail):
    if not condition:
        raise ValueError(detail)


def check_academy(name, log, image):
    if name in ('cancel', 'read'):
        academy_lessons.verify('lesson' if name == 'read' else name, log)
    if name == 'cancel':
        require('progress played 00000000/00000000 solved 00000000/00000000' in log.read_text(), log)
        return
    if name == 'victory':
        data = log.read_text()
        for marker in ('cards 200 field 0/4007 battle 0 action 0 hand 6783 5162',
                       'puzzle 2 result 1 played 00000004 solved 00000004',
                       'campaign 12445 mode 28', 'lesson 12500 28 2 ',
                       'transition 13822 frame 13832 mode 8 ', 'transition 15438 frame 15448 mode 6 '):
            require(marker in data, marker)
        commands = {int(r[1]):list(map(int,r[16:28])) for r in map(str.split,data.splitlines())
                    if r and r[0] == 'command'}
        for tick, own, other, lp in ((8484,6734,4007,1400),(9920,4007,6734,1400),
                                     (11549,4007,0,0)):
            require(commands[tick] == [1500,lp,0,0,own,0,0,0,0,other,0,0], tick)
    require(struct.unpack_from('<I', image, 0x1888)[0] == (8 if name == 'read' else 0), name)
    require(struct.unpack_from('<4I', image, 0x18b0) ==
            (0 if name == 'read' else 4, 0, 4 if name == 'victory' else 0, 0), name)
    require(struct.unpack_from('<I', image, 0xa60)[0] == (663 if name == 'victory' else 513), name)


def replay(args, name, frames, keys, source, generation, check):
    before = source.read_bytes()
    out = args.out/name
    inputs = ''.join(f'{keys.get(i,0)}\n' for i in range(frames))
    if not args.verify:
        out.mkdir(parents=True)
        (args.out/(name+'.input')).write_text(inputs)
    require((args.out/(name+'.input')).read_text() == inputs, name+' inputs')
    for target, other in [('host','win'),('win','host')]:
        device = out/(target+'.bin')
        log = out/(target+'.log')
        folder = out/other
        if not args.verify:
            play(args.rom, out, target, keys, frames, source.resolve())
        saved = device.read_bytes()
        require('fixture ' not in log.read_text() and f'tick {frames-1} ' in log.read_text(), log)
        if name == 'cancel':
            require(saved == before, name)
            check(name, log, None)
            continue
        image = saved_generation(before, saved, generation+1)
        check(name, log, image)
        if not args.verify:
            folder.mkdir()
            play(args.rom, folder, other, {**CASES['skip'][1],510:16,540:1},1200,device.resolve())
        loaded = (folder/(other+'.bin')).read_bytes()
        trace = folder/(other+'.log')
        require(saved == loaded == device.read_bytes() and 'tick 1199 ' in trace.read_text(), trace)
        prefixes = ('backup name ',) if check is check_closet else ('progress ', 'backup name ')
        for prefix in prefixes:
            line = next(s for s in log.read_text().splitlines() if s.startswith(prefix))
            require(line in trace.read_text().splitlines(), trace)
        if name == 'loss':
            puzzle_save.check(before, saved, log, loaded, trace)
    require((out/'host.log').read_text() == (out/'win.log').read_text(), name+' trace')
    require(source.read_bytes() == before and
            (out/'host.bin').read_bytes() == (out/'win.bin').read_bytes(), name)
    if args.oracle and check is check_closet:
        ds = saved_generation(before,(args.oracle/(name+'.ds.bin')).read_bytes(),generation+1)
        require(ds[4:] == image[4:], name+' EUR payload except play time')
    if args.oracle and name == 'victory':
        ds = saved_generation(before,(args.oracle/'victory.ds.bin').read_bytes(),2)
        require(ds[0xa60:0xa64] == image[0xa60:0xa64] and
                ds[0x1868:0x18c4] == image[0x1868:0x18c4], name)
        print('EUR differing payload bytes',sum(x != y for x,y in zip(ds,image)))
    print(name, frames, 'host + win OK')


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    for key in ('rom','source','out'):
        parser.add_argument(key,type=Path)
    parser.add_argument('--campaign',type=Path,help='also run closet from g021 and g066')
    parser.add_argument('--verify',action='store_true')
    parser.add_argument('--oracle',type=Path)
    args = parser.parse_args()
    args.rom = args.rom.resolve()
    os.environ.update(GX_TEST_LESSONS='1',GX_TEST_COMMANDS='1')
    for name, frames, keys in academy():
        replay(args,name,frames,keys,args.source,1,check_academy)
    if args.campaign:
        os.environ.pop('GX_TEST_LESSONS')
        os.environ.pop('GX_TEST_COMMANDS')
        os.environ['GX_TEST_PDA'] = '1'
        for name, frames, keys, gen in closet():
            source = args.campaign/f'g{gen:03}'/'host.bin'
            replay(args,name,frames,keys,source,gen,check_closet)


if __name__ == '__main__':
    main()
