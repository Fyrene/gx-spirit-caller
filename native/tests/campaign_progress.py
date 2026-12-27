"""Five accelerated results, starting only from the natural day-three victory."""
from pathlib import Path
import os
import struct
import subprocess
import sys
from opening_campaign import play
from shop_campaign import saved_generation
from victory_campaign import finish


def controls():
    keys = {530: 1, 600: 1, 990: 16, 1020: 1}
    # Move to the next duelist, confirm, advance the script and results.
    for start, diagonal, split, straight, end, confirm, begin, stop, interval in (
        (1250, 144, 1258, 16, 1304, 1360, 1620, 3400, 80),
        (6000, 96, 6036, 32, 6059, 6120, 6390, 10500, 80),
        (11000, 144, 11022, 128, 11037, 11120, 11390, 15500, 80),
        (16000, 96, 16032, 64, 16042, 16120, 16390, 20500, 80),
        (21000, 144, 21021, 128, 21064, 21120, 21390, 24330, 80),
    ):
        keys.update(dict.fromkeys(range(start, split), diagonal))
        keys.update(dict.fromkeys(range(split, end), straight))
        keys[confirm] = keys[confirm + 20] = 1
        keys.update(dict.fromkeys(range(begin, stop, interval), 1))
    keys.update(dict.fromkeys(range(4000, 5800, 90), 1))
    keys.update(dict.fromkeys((5870, 10700, 15700, 20800), 2))
    keys.update({t+1000: k for t, k in finish().items() if t >= 25310})
    return ''.join(f'{keys.get(t, 0)}\n' for t in range(27600)).encode()


def check(rom, source, out, verify):
    previous = source.read_bytes()
    pads = controls()
    if not verify:
        out.mkdir()
        (out/'input').write_bytes(pads)
        env = dict(os.environ, GX_TEST_BOOT='1', GX_TEST_COMMANDS='1',
                   GX_TEST_DECK='1', GX_TEST_SCHEDULE='1')
        for target, cmd, prefix in (('host', ['direct/host/campaign-test'], ''),
                                    ('win', ['wine', 'direct/win64/campaign-test.exe'], 'Z:')):
            with (out/(target+'.log')).open('xb') as log:
                subprocess.run(cmd + [prefix+str(rom), str(out/(target+'.bin')), '-', '27600',
                                      str(source)], input=pads, env=env, stderr=log, check=True)
    if (out/'input').read_bytes() != pads:
        raise ValueError('different controller inputs')
    lines = (out/'host.log').read_text().splitlines()
    if lines != (out/'win.log').read_text().splitlines():
        raise ValueError('target traces differ')
    if [s for s in lines if s.startswith('earned ')] != [
            'earned 4406 level 1 exp 164 points 598', 'earned 8516 level 1 exp 242 points 888',
            'earned 13516 level 1 exp 320 points 1294', 'earned 19556 level 2 exp 34 points 2024',
            'earned 23836 level 2 exp 112 points 2870']:
        raise ValueError('wrong reward progression')
    for prefix in ('fixture ', 'campaign '):
        if sum(s.startswith(prefix) for s in lines) != 5:
            raise ValueError(prefix)
    if not any(s.startswith('tick 27599 mode 6 ') for s in lines):
        raise ValueError('missing dorm')
    result = (out/'host.bin').read_bytes()
    if result != (out/'win.bin').read_bytes() or previous != source.read_bytes():
        raise ValueError('unexpected backup difference')
    data = saved_generation(previous, result, 5)
    # SystemWork starts at 12, Duelist_GetRecord uses 24-byte person slots.
    # Duelist_GetPerson maps ID 69 to person 65.
    if (struct.unpack_from('<HI8xI', data, 0xa52) != (2, 112, 2870) or
            (data[32+24], data[32+64*24]) != (2, 4)):
        raise ValueError('level, experience, DP or win records')
    # At time 255 the door is unavailable. Use the bed before leaving.
    keys = {530: 1, 600: 1, 990: 16, 1006: 16, 1022: 1, 1096: 128, 1125: 1}
    keys.update(dict.fromkeys(range(1220, 2010, 90), 1))
    os.environ.update(GX_TEST_BOOT='1', GX_TEST_SCHEDULE='1')
    for target in ('host', 'win'):
        folder = out/('overnight-'+target)
        folder.mkdir()
        for reader in ('host', 'win'):
            events = play(rom, folder, reader, keys, 2150, out/(target+'.bin'))
            log = (folder/(reader+'.log')).read_text()
            if (not events[-1].endswith('chapter 3/3 points 2870') or
                    'calendar 693 day 3 time 255' not in log or
                    'calendar 1267 day 4 time 0' not in log or
                    'schedule 2100 time 8 place 0 level 2 chapter 3/3' not in log or
                    (folder/(reader+'.bin')).read_bytes() != result):
                raise ValueError('overnight reload failed')
    print('Five accelerated outcomes, level two, generation five and cross-loads OK')


if __name__ == '__main__':
    check(*(Path(s).resolve() for s in sys.argv[1:4]), '--verify' in sys.argv)
