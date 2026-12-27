"""Chapter 3. Run from the GXS6 test directory with disposable devices only."""
from pathlib import Path
import os
import struct
import subprocess
import sys

import numpy as np
from boot_encounter import controls
from flip_campaign import route
from opening_campaign import play
from shop_campaign import saved_generation
from victory_campaign import finish


def daytime(day):
    keys = {530: 1, 600: 1, 990: 16, 1006: 16, 1022: 1, 1096: 128, 1125: 1,
            2470: 16, 2500: 1, 3850: 2, 4100: 2, 4350: 32, 4400: 1, 4430: 1}
    keys.update(dict.fromkeys(range(1220, 2010, 90), 1))
    keys.update(dict.fromkeys(range(2690, 3130, 72), 1))
    # Directional pad displacements to the observed positions in West.
    moves = [(-48, -64), (27, 75)]
    if day == 4:
        moves += [(-32, -59), (43, 5), (-59, -43), (-5, 80)]
    else:
        moves += [(-37, -21), (11, -59), (16, 69), (-27, -43), (-75, 11)]
    for i, (x, y) in enumerate(moves):
        t = 5100 + 5000*i + (23 if i >= 2 else 0)
        for j in range(max(abs(x), abs(y))):
            keys[t+j] = ((16 if x > 0 else 32) if j < abs(x) else 0) | (
                (128 if y > 0 else 64) if j < abs(y) else 0)
        keys[t+120] = keys[t+140] = 1
        keys.update(dict.fromkeys(range(t+390, min(t+4500, 38550), 80), 1))
        if t < 35000:
            keys[t+4700] = 2
    offset, first = (10200, 25000) if day == 4 else (14000, 25310)
    keys.update({t+offset: v for t, v in finish().items() if t >= first})
    return keys, 36800 if day == 4 else 40600


def accelerated(rom, source, out, seq, keys, ticks, verify):
    original = source.read_bytes()
    pads = ''.join(f'{keys.get(i, 0)}\n' for i in range(ticks)).encode()
    if not verify:
        out.mkdir()
        (out/'input').write_bytes(pads)
        for name, cmd, drive in (('host', ['direct/host/campaign-test'], ''),
                                 ('win', ['wine', 'direct/win64/campaign-test.exe'], 'Z:')):
            with (out/(name+'.log')).open('xb') as log:
                subprocess.run(cmd+[drive+str(rom), str(out/(name+'.bin')), '-', str(ticks),
                                    str(source)], input=pads, stderr=log, check=True)
    if (out/'input').read_bytes() != pads or source.read_bytes() != original:
        raise ValueError('input changed')
    result = (out/'host.bin').read_bytes()
    log = (out/'host.log').read_text()
    if log != (out/'win.log').read_text() or result != (out/'win.bin').read_bytes():
        raise ValueError('different native targets')
    count, rewards, wins = {
        6: (6, (3, 120, 5994), (0, 6, 5, 1)),
        7: (7, (4, 74, 9738), (0, 10, 7, 2)),
        8: (1, (4, 172, 9874), (1, 10, 7, 2)),
    }[seq]
    if log.count('\nfixture ') != count or log.count('\nearned ') != count:
        raise ValueError('missing results')
    if seq == 8 and 'campaign 4482 mode 6' not in log:
        raise ValueError('night duel did not return to dorm')
    data = saved_generation(original, result, seq)
    if (struct.unpack_from('<HI8xI', data, 0xa52) != rewards or
            struct.unpack_from('<II', data, 0x928) != (3, 4 if seq == 8 else 3) or
            tuple(data[32+24*(i-1)] for i in (1, 2, 65, 66)) != wins):
        raise ValueError('unexpected reward, chapter or record')
    print('generation', seq, 'accelerated outcomes', count, 'level/XP/DP', rewards, 'wins', wins)
    return out/'host.bin'


def night(rom, source, out, verify):
    original = source.read_bytes()
    pads = route()[:1350]+[int(i % 90 == 20) for i in range(1350, 3100)]
    oracle = out/'eur'
    if not verify:
        out.mkdir()
        (out/'ds-pads').write_text(''.join(f'{p}\n' for p in pads))
        script = Path(__file__).resolve().with_name('mail_reference.py')
        subprocess.run([sys.executable, '-B', script, rom, source, out/'ds-pads', oracle, '--night'],
                       cwd=script.parents[1], check=True)
    rows = np.loadtxt(oracle/'rows.txt', dtype=np.int64)
    if list(map(int, (out/'ds-pads').read_text().split())) != pads or (oracle/'device.bin').read_bytes() != original:
        raise ValueError('unexpected DS input or save')
    keys = controls(rows, pads)
    count = int(rows[-1, 1])+1
    if not verify:
        for target in ('host', 'win'):
            play(rom, out, target, keys, count, source, frames=True)
    log = (out/'host.log').read_text()
    if (log != (out/'win.log').read_text() or 'fixture ' in log or
            source.read_bytes() != original or any((out/(t+'.bin')).read_bytes() != original
                                                   for t in ('host', 'win'))):
        raise ValueError('night trace or save')
    if (rows[rows[:, 8] == 1][0, 1] != 1155 or rows[rows[:, 2] == 52][0, 1] != 2040 or
            'transition 2040 frame 2040 mode 52' not in log):
        raise ValueError('different night encounter')
    # title-run traces state before the next iteration, EUR after retro_run.
    pc = {int(s[1])-1: (int(s[3]), int(s[5]), int(s[9]))
          for s in map(str.split, log.splitlines()) if s and s[0] == 'tick'}
    _, index, counts = np.unique(rows[:, 1], return_index=True, return_counts=True)
    single = index[counts == 1]
    dorm = single[rows[single, 2] == 6]
    diff = [r[1] for r in rows[dorm] if pc.get(r[1]) != tuple(r[[2, 3, 10]])]
    print('dorm state', len(dorm)-len(diff), '/', len(dorm), 'first differences', diff[:4])
    def screens(f):
        return np.memmap(f, '<u2', 'r').reshape(-1, 2, 192, 256)
    host, win = (screens(out/(t+'.rgb555')) for t in ('host', 'win'))
    ref = screens(oracle/'screens.bin')
    for start in range(0, len(host), 32):
        if not np.array_equal(host[start:start+32], win[start:start+32]):
            raise ValueError('native image divergence')
    exact = sum(np.array_equal(host[rows[i, 1]], ref[i]) for i in dorm)
    print('dorm pairs', exact, '/', len(dorm))
    if len(dorm) != 1342 or len(diff) > 3 or exact < 1324:
        raise ValueError('night state or image regression')
    keys.update(dict.fromkeys(range(3500, 5000, 78), 1))
    keys.update({t-20000: k for t, k in finish().items() if t >= 25310})
    return keys, 6700


if __name__ == '__main__':
    rom, source, day4, day5, oracle, result = (Path(s).resolve() for s in sys.argv[1:7])
    verify = '--verify' in sys.argv
    os.environ.update(GX_TEST_BOOT='1', GX_TEST_SCHEDULE='1')
    for day, folder in ((4, day4), (5, day5)):
        source = accelerated(rom, source, folder, day+2, *daytime(day), verify)
    keys, ticks = night(rom, source, oracle, verify)
    accelerated(rom, source, result, 8, keys, ticks, verify)
