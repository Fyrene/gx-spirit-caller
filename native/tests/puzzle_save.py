"""Continue from the first loss, play a puzzle, save at the dorm and cross-load."""
import os
from pathlib import Path
import struct
import sys

from academy_lessons import cases, route, play, verify
from opening_campaign import CASES
from shop_campaign import second_generation


def inputs():
    _, _, keys = next(case for case in cases() if case[0] == 'puzzle')
    # Same walking route as after a shop visit, with the extra reference room dialogue.
    keys.update({t+412:k for t,k in route(True).items() if 8020 <= t <= 8900})
    keys.update({t+832:k for t,k in route(True).items() if t >= 8640})
    return keys


def progress(path):
    lines = path.read_text().splitlines()
    if not any(line.startswith('progress played 00000004/00000000 solved 00000000/00000000 ')
               for line in lines):
        raise ValueError(f'{path}: expected only puzzle 2 played, none solved')
    return lines


def check(source, saved, log, reloaded, reload_log):
    verify('puzzle', log)
    lines = progress(log)
    for prefix in ('transition 9502 frame 9512 mode 4 ', 'transition 9838 frame 9848 mode 6 ',
                   'tick 10292 mode 6 step 2 result 0 pc 29', 'tick 10311 mode 6 step 2 result 0 pc 30'):
        if not any(s.startswith(prefix) for s in lines):
            raise ValueError(prefix)
    img = second_generation(source, saved)
    if struct.unpack_from('<4I', img, 0x18b0) != (4, 0, 0, 0):
        raise ValueError('unexpected puzzle flags in device')
    if saved != reloaded or not any(s.startswith('transition 586 frame 593 mode 4 ')
                                     for s in progress(reload_log)):
        raise ValueError('cross-load or map transition')
    return img


def run(rom, source, out):
    before = source.read_bytes()
    out.mkdir()
    os.environ['GX_TEST_LESSONS'] = '1'
    keys = inputs()
    (out/'input').write_text(''.join(f'{keys.get(t,0)}\n' for t in range(11332)))
    devices = []
    for target, other in [('host','win'), ('win','host')]:
        play(rom, out, target, keys, 11332, source)
        device = (out/(target+'.bin')).resolve()
        saved = device.read_bytes()
        reload = out/other
        reload.mkdir()
        play(rom, reload, other, {**CASES['skip'][1], 510:16, 540:1}, 1200, device)
        check(before, saved, out/(target+'.log'), (reload/(other+'.bin')).read_bytes(),
              reload/(other+'.log'))
        if device.read_bytes() != saved or before != source.read_bytes():
            raise ValueError('source changed')
        devices.append(saved)
    if devices[0] != devices[1]:
        raise ValueError('different devices')
    print('Puzzle 2, loss, dorm save and both cross-loads passed')


def compare(source, saved, oracle):
    src = source.read_bytes()
    pc, ds = [second_generation(src, p.read_bytes()) for p in (saved, oracle/'device.bin')]
    if pc[0x1868:0x18c4] != ds[0x1868:0x18c4]:
        raise ValueError('tutorial or puzzle flags differ')
    delta = [i for i in range(len(pc)) if pc[i] != ds[i]]
    print('EUR puzzle flags agree, differing save bytes', len(delta), *map(hex, delta))


if __name__ == '__main__':
    if sys.argv[1] == 'compare':
        compare(*map(Path, sys.argv[2:]))
    else:
        run(Path(sys.argv[1]).resolve(), Path(sys.argv[2]).resolve(), Path(sys.argv[3]))
