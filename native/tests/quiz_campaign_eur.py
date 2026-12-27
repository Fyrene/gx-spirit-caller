"""Independent DS comparison of the day 15 exam from generation 17."""
from pathlib import Path
import os
import subprocess
import sys
import numpy as np
from boot_encounter import controls
from chapter_four import route
from opening_campaign import play


def compare(rom, source, out, verify):
    original = source.read_bytes()
    events = {40: 1, 110: 1, 510: 16, 540: 1}
    for t, pad in enumerate(map(int, route(18).split())):
        if 1300 <= t < 12600 and pad:
            events[t-(390 if t < 4200 else 310)] = pad
    pads = [events.get(i, 0) for i in range(12700)]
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
        raise ValueError('unexpected physical inputs')
    if not verify:
        os.environ.update(GX_TEST_BOOT='1', GX_TEST_SCHEDULE='1')
        for target in ('host', 'win'):
            play(rom, out, target, keys, int(rows[-1, 1])+1, source, frames=True)
    for path in (source, oracle/'device.bin', out/'host.bin', out/'win.bin'):
        if path.read_bytes() != original:
            raise ValueError('unexpected save write')
    log = (out/'host.log').read_text()
    quiz = np.flatnonzero(rows[:, 2] == 44)
    if (log != (out/'win.log').read_text() or 'fixture ' in log or
            'transition 5925 frame 5925 mode 44' not in log or
            'transition 11372 frame 11372 mode 4' not in log or
            rows[quiz[0], 1] != 5925 or tuple(rows[quiz[-1]+1, 1:3]) != (11372, 4)):
        raise ValueError('unexpected scene boundaries')

    def frames(path):
        return np.memmap(path, '<u2', 'r').reshape(-1, 2, 192, 256)
    host, win, eur = map(frames, (out/'host.rgb555', out/'win.rgb555', oracle/'screens.bin'))
    for start in range(0, len(host), 32):
        if not np.array_equal(host[start:start+32], win[start:start+32]):
            raise ValueError('native display mismatch')
    _, index, counts = np.unique(rows[:, 1], return_index=True, return_counts=True)
    single = index[(counts == 1) & (rows[index, 2] == 44)]
    exact = np.array([(host[rows[i, 1]] == eur[i]).all(axis=(1, 2)) for i in single])
    pairs = exact.all(1)
    print('quiz', len(single), 'upper/lower', exact.sum(0), 'pairs', pairs.sum(),
          'first differences', rows[single[~pairs][:5], 1])
    if len(single) != 5436 or pairs.sum() < 5283 or (exact.sum(0) < [5290, 5429]).any():
        raise ValueError('quiz comparison regression')


if __name__ == '__main__':
    compare(*(Path(arg).resolve() for arg in sys.argv[1:4]), '--verify' in sys.argv)
