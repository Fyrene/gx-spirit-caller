"""Independent DS comparisons of the day 15 exam and the chapter 12 encounter."""
from pathlib import Path
import os
import subprocess
import sys
import numpy as np
from boot_encounter import controls
from chapter_four import route
from opening_campaign import play


def compare(rom, source, out, verify, chumley=False):
    original = source.read_bytes()
    events = {40: 1, 110: 1, 510: 16, 540: 1}
    if chumley:
        # Physical inputs differ from the PC-only route. The observed NPC
        # position on this clock is (216, 328), not (56, 312).
        for t, pad in enumerate(map(int, route(27).split())):
            if 1300 <= t < 4850 and pad:
                events[t-390] = pad
        events.update(dict.fromkeys(range(4460, 4498), 32))
        events.update({4580: 1, 4600: 1})
        events.update(dict.fromkeys(range(4850, 9000, 80), 1))
        pads = [events.get(i, 0) for i in range(9800)]
    else:
        for t, pad in enumerate(map(int, route(18).split())):
            if 1300 <= t < 12600 and pad:
                events[t-(390 if t < 4200 else 310)] = pad
        pads = [events.get(i, 0) for i in range(12700)]
    inputs = out/('pads' if chumley else 'ds-pads')
    oracle = out/'eur'
    if not verify:
        out.mkdir()
        inputs.write_text(''.join(f'{v}\n' for v in pads))
        script = Path(__file__).resolve().with_name('mail_reference.py')
        subprocess.run([sys.executable, '-B', script, rom, source, inputs, oracle, '--story'],
                       cwd=script.parents[1], check=True)
    rows = np.loadtxt(oracle/'rows.txt', dtype=np.int64)
    keys = controls(rows, pads)
    if list(map(int, inputs.read_text().split())) != pads:
        raise ValueError('unexpected physical inputs')
    if not verify:
        os.environ.update(GX_TEST_BOOT='1', GX_TEST_SCHEDULE='1')
        for target in ('host', 'win'):
            play(rom, out, target, keys, int(rows[-1, 1])+1, source, frames=True)
    for path in (source, oracle/'device.bin', out/'host.bin', out/'win.bin'):
        if path.read_bytes() != original:
            raise ValueError('unexpected save write')
    log = (out/'host.log').read_text()
    if log != (out/'win.log').read_text() or 'fixture ' in log:
        raise ValueError('unexpected trace')
    if chumley:
        entry = np.flatnonzero(rows[:, 6] == 13)
        if (not entry.size or tuple(rows[entry[0], [1, 4, 6, 7]]) != (5063, 80, 13, 1)
                or 'person 4800 slot 1 kind 0 id 3 xy 216 328' not in log
                or 'schedule 5040 time 80 place 0 level 6 chapter 12/1' not in log
                or 'schedule 5070 time 80 place 0 level 6 chapter 13/1' not in log):
            raise ValueError('unexpected Chumley encounter')
    else:
        quiz = np.flatnonzero(rows[:, 2] == 44)
        if ('transition 5925 frame 5925 mode 44' not in log or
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
    single = index[(counts == 1) & (rows[index, 2] == (4 if chumley else 44))]
    exact = np.array([(host[rows[i, 1]] == eur[i]).all(axis=(1, 2)) for i in single])
    pairs = exact.all(1)
    print('Chumley' if chumley else 'quiz', len(single), 'upper/lower', exact.sum(0), 'pairs', pairs.sum(),
          'first differences', rows[single[~pairs][:5], 1])
    if chumley:
        if len(single) != 9084 or pairs.sum() < 7448 or (exact.sum(0) < [7460, 9047]).any():
            raise ValueError('Chumley comparison regression')
    elif len(single) != 5436 or pairs.sum() < 5283 or (exact.sum(0) < [5290, 5429]).any():
        raise ValueError('quiz comparison regression')


if __name__ == '__main__':
    compare(*(Path(arg).resolve() for arg in sys.argv[1:4]), '--verify' in sys.argv, '--chumley' in sys.argv)
