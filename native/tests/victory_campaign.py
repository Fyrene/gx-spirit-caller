"""Continue the real FLIP encounter to a victory, dorm save and cold reload."""
from pathlib import Path
import os
import struct
import sys
import numpy as np

from boot_encounter import controls
from flip_campaign import route
from opening_campaign import play, run
from shop_campaign import saved_generation


def finish():
    # Main loop counter after the last recorded draw in flip_campaign.
    keys = {}
    # Turn three, Kanan.
    keys.update({9820: 1, 10060: 1, 10120: 1, 10510: 2, 10580: 16, 10640: 1,
                 10800: 1, 10860: 1, 10920: 1, 11000: 1})
    keys.update({11450: 2, 11520: 16, 11580: 16, 11640: 1, 11810: 1, 12700: 1})
    # Turn five, Feral Imp.
    keys.update({13000: 16, 13050: 16, 13100: 1, 13160: 1, 13550: 2, 13620: 16,
                 13680: 1, 13800: 1, 13860: 1, 13920: 1, 14000: 1, 14500: 1,
                 14560: 1, 14620: 1, 14680: 1})
    keys.update({15200: 2, 15270: 16, 15330: 16, 15390: 1, 15560: 1, 16450: 1})
    # Turn seven, Muka Muka.
    keys.update({16750: 16, 16800: 16, 16850: 1, 16910: 1, 17300: 2, 17370: 16,
                 17430: 1, 17550: 1, 17610: 1, 17670: 1, 17750: 1, 18250: 1,
                 18310: 1, 18370: 1, 18430: 1, 18950: 1, 19010: 1, 19070: 1, 19130: 1})
    keys.update({19650: 2, 19720: 16, 19780: 16, 19840: 1, 20010: 1, 20900: 1})
    # Turn nine, attack and acknowledge the result.
    keys.update({21300: 2, 21370: 16, 21430: 1, 21550: 1, 21610: 1, 21670: 1,
                 21750: 1, 22250: 1, 22310: 1, 22370: 1, 22430: 1, 22950: 1,
                 23010: 1, 23070: 1, 23130: 1})
    keys.update(dict.fromkeys(range(23600, 24700, 120), 1))
    keys.update({25000: 1, 25020: 128, 25040: 128, 25060: 1, 25310: 16,
                 25326: 16, 25342: 1, 25434: 1, 25510: 1, 25590: 1,
                 25650: 1, 25720: 1, 25810: 1})
    return keys


def inputs(flip):
    ds = np.loadtxt(flip/'eur/rows.txt', dtype=np.int64)
    prefix = controls(ds, route())
    if ds[-1, 1] != 9776:
        raise ValueError('unexpected opening length')
    return {**prefix, **finish()}


def verify(rom, source, out):
    previous = source.read_bytes()
    logs = []
    for target in ('host', 'win'):
        log = (out/(target+'.log')).read_text()
        for event in ('calendar 1251 day 3', 'transition 5075 frame 5075 mode 52',
                      'tick 22636 pad 0 turn 9 side 0 phase 3 hand 6 LP 8000/0',
                      'campaign 23766 mode 4', 'earned 23766 level 1 exp 78 points 424',
                      'transition 25106 frame 25106 mode 6'):
            if event not in log:
                raise ValueError((target, event))
        logs.append(log)
        save = (out/(target+'.bin')).resolve()
        data = saved_generation(previous, save.read_bytes(), 4)
        if struct.unpack_from('<HI8xI', data, 0xa52) != (1, 78, 424):
            raise ValueError('wrong reward')
        events = run(rom, out/('load-'+target), save)
        if not events[-1].endswith('chapter 3/3 points 424'):
            raise ValueError('reload failed')
    if logs[0] != logs[1] or (out/'host.bin').read_bytes() != (out/'win.bin').read_bytes():
        raise ValueError('native victory divergence')
    if source.read_bytes() != previous:
        raise ValueError('unexpected source change')
    print('Victory, return and fourth generation OK')


def record(rom, source, flip, out):
    keys = inputs(flip)
    out.mkdir()
    (out/'input').write_text(''.join(f'{keys.get(t, 0)}\n' for t in range(26600)))
    pads = route() + [keys.get(t, 0) for t in range(9777, 26600)]
    (out/'ds-pads').write_text(''.join(f'{v}\n' for v in pads))
    os.environ.update(GX_TEST_BOOT='1', GX_TEST_COMMANDS='1', GX_TEST_DECK='1', GX_TEST_SCHEDULE='1')
    for target in ('host', 'win'):
        play(rom, out, target, keys, 26600, source)


if __name__ == '__main__':
    rom, source, flip, out = (Path(v).resolve() for v in sys.argv[1:5])
    if '--verify' not in sys.argv:
        record(rom, source, flip, out)
    elif inputs(flip) != {i: int(v) for i, v in enumerate((out/'input').read_text().split()) if int(v)}:
        raise ValueError('unexpected input')
    os.environ.pop('GX_TEST_BOOT', None)
    verify(rom, source, out)
