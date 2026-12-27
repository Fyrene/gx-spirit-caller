"""Recheck generation 13 on the DS logical clock with a disposable generation 12."""
from pathlib import Path
import os
import subprocess
import sys
import numpy as np
from chapter_four import route
from boot_encounter import controls
from opening_campaign import play
from shop_campaign import saved_generation


def compare(rom, source, out, verify):
    original = source.read_bytes()
    # Separate physical samples for the private oracle. Host inputs below
    # come from the observed loop counter, never a simulated VBlank offset.
    events = {40: 1, 110: 1, 510: 16, 526: 16, 542: 1, 616: 128, 645: 1}
    for t, pad in enumerate(map(int, route(13).split())):
        if t >= 1220 and pad:
            events[t-(455 if t < 2100 else 370)] = pad
    pads = [events.get(i, 0) for i in range(7000)]
    oracle = out/'eur'
    if not verify:
        out.mkdir()
        (out/'ds-pads').write_text(''.join(f'{v}\n' for v in pads))
        script = Path(__file__).resolve().with_name('mail_reference.py')
        subprocess.run([sys.executable, '-B', script, rom, source, out/'ds-pads', oracle, '--story'],
                       cwd=script.parents[1], check=True)
    rows = np.loadtxt(oracle/'rows.txt', dtype=np.int64)
    keys = controls(rows, pads)
    if list(map(int, (out/'ds-pads').read_text().split())) != pads:
        raise ValueError('unexpected pads')
    if not verify:
        os.environ.update(GX_TEST_BOOT='1', GX_TEST_SCHEDULE='1')
        for target in ('host', 'win'):
            play(rom, out, target, keys, int(rows[-1, 1])+1, source, frames=True)
    if source.read_bytes() != original or (out/'host.bin').read_bytes() != (out/'win.bin').read_bytes():
        raise ValueError('different device or source')
    pc, ds = [saved_generation(original, path.read_bytes(), 13)
              for path in (out/'host.bin', oracle/'device.bin')]
    diff = [i for i, (a, b) in enumerate(zip(pc, ds)) if a != b]
    if set(diff) - {0, 1, *range(0x81c, 0x820)}:
        raise ValueError(('unexpected differences', diff[:16]))
    log = (out/'host.log').read_text()
    if (log != (out/'win.log').read_text() or 'fixture ' in log or
            'transition 5837 frame 5837 mode 6' not in log or
            'chapter 5/1 points 10436' not in log or
            not any(r[1] == 5837 and r[2] == 6 and r[6] == 5 and r[7] == 1 for r in rows)):
        raise ValueError('unexpected return')
    def frames(path):
        return np.memmap(path, '<u2', 'r').reshape(-1, 2, 192, 256)
    host, win, eur = map(frames, (out/'host.rgb555', out/'win.rgb555', oracle/'screens.bin'))
    for start in range(0, len(host), 32):
        if not np.array_equal(host[start:start+32], win[start:start+32]):
            raise ValueError('native display mismatch')
    _, index, counts = np.unique(rows[:, 1], return_index=True, return_counts=True)
    single = index[counts == 1]
    exact = sum(np.array_equal(host[rows[i, 1]], eur[i]) for i in single)
    print('generation 13, EUR differences', list(map(hex, diff)), 'pairs', exact, '/', len(single))


if __name__ == '__main__':
    compare(*(Path(arg).resolve() for arg in sys.argv[1:4]), '--verify' in sys.argv)
