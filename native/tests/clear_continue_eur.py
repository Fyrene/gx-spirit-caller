"""Compare the last tournament opening or Continue after credits, without LP fixtures."""
import os
from pathlib import Path
import subprocess
import sys
import numpy as np
from boot_encounter import controls
from opening_campaign import play


def tournament():
    keys = {40: 1, 110: 1, 510: 16, 540: 16, 556: 1, 630: 128, 659: 1, 754: 1,
            2060: 16, 2090: 1, 3740: 128, 3770: 128, 3800: 128, 3830: 1}
    keys.update(dict.fromkeys(range(862, 1562, 90), 1))
    keys.update(dict.fromkeys(range(2280, 3400, 72), 1))
    keys.update(dict.fromkeys(range(4090, 6470, 82), 1))
    pads = [keys.get(t, 0) for t in range(8300)]
    return pads


def check_board(log, rows):
    # Compare the same 22 fields as boot_encounter.report at unique DS frames.
    frames = {}
    for row in rows[rows[:, 2] == 52]:
        frames[row[1]] = row if row[1] not in frames else None
    samples = []
    differences = {}
    for line in log.splitlines():
        s = line.split()
        if line.startswith('board '):
            frame = int(s[3])
            fields = list(map(int, [s[7], s[9], s[11], s[13], *s[15].split('/')]))
        if line.startswith('selection ') and frames.get(frame) is not None:
            fields += [int(s[i]) for i in (3, 5, 7, 9, 11)] + list(map(int, s[13:]))
            for i, (pc, ds) in enumerate(zip(fields, frames[frame][3:25], strict=True)):
                if pc != ds:
                    differences.setdefault(i, []).append(frame)
            samples.append((frame, np.array_equal(fields, frames[frame][3:25])))
    print('combat', sum(ok for _, ok in samples), '/', len(samples),
          'first difference', next((t for t, ok in samples if not ok), None))

    # Known disagreement in the hand count and phase only. Permit improvements.
    if len(samples) < 1880 or set(differences) - {2, 3} or sum(map(len, differences.values())) > 30:
        raise ValueError(('opening regression', differences))
    for field, ticks in differences.items():
        print('field', field, 'differences', len(ticks), 'first/last', ticks[0], ticks[-1])


def check_queue(log, oracle):
    # Compare timed engine events. No frame or queue state is supplied to the game.
    ds = np.loadtxt(oracle/'queue.txt', dtype=np.int64)
    pc = np.array([list(map(int, line.split()[1:])) for line in log.splitlines()
                   if line.startswith('queue ')])
    for name, rows in [('EUR', ds), ('native', pc)]:
        def first(mask):
            return int(rows[mask][0, 0])

        opening = first(rows[:, 1] == 1)
        message = first(rows[:, 7] == 26)
        step = first((rows[:, 7] == 26) & (rows[:, 8] == 2))
        draw = first((rows[:, 1] == 85) & (rows[:, 7] == 12))
        gaps = np.diff(rows[(rows[:, 0] >= 6705) & (rows[:, 0] <= message), 0])
        print(name, 'opening, first observed message, step 2, draw', opening, message,
              step, draw, 'unobserved counters', sum(gaps[gaps > 1]-1))
        if not (opening < message < step < draw and draw-step == 3):
            raise ValueError(('unexpected queue order', name))


def compare(rom, source, out, verify, final, queue):
    original = source.read_bytes()
    keys = {40: 1, 112: 1, 523: 16, 553: 1}
    pads = tournament() if final else [keys.get(t, 0) for t in range(1250)]
    if queue:
        pads = pads[:6920]
        os.environ['GX_TEST_QUEUE'] = '1'
    oracle = out/'eur'
    if not verify:
        out.mkdir()
        (out/'pads').write_text(''.join(f'{v}\n' for v in pads))
        script = Path(__file__).resolve().with_name('mail_reference.py')
        subprocess.run([sys.executable, '-B', script, rom, source, out/'pads', oracle, '--deck-play' if final else '--story'],
                       cwd=script.parents[1], check=True)
    rows = np.loadtxt(oracle/'rows.txt', dtype=np.int64)
    keys = controls(rows, pads)
    if list(map(int, (out/'pads').read_text().split())) != pads:
        raise ValueError('different inputs')
    if not verify:
        os.environ.update(GX_TEST_BOOT='1', GX_TEST_SCHEDULE='1', GX_TEST_DECK='1', GX_TEST_COMMANDS='1')
        for target in ('host', 'win'):
            play(rom, out, target, keys, int(rows[-1, 1])+1, source, frames=not queue)
    for path in (source, oracle/'device.bin', out/'host.bin', out/'win.bin'):
        if path.read_bytes() != original:
            raise ValueError(('unexpected save change', path))
    log = (out/'host.log').read_text()
    if log != (out/'win.log').read_text() or 'fixture ' in log:
        raise ValueError('different native runs')
    modes = rows[np.r_[True, np.diff(rows[:, 2]) != 0]]
    if final:
        expected = [[488, 2], [690, 6], [1912, 4], [3799, 8], [5893, 52]]
        status = 'chapter 44/1 points 190986'
        if not queue:
            check_board(log, rows)
    else:
        expected = [[488, 2], [692, 6], [1066, 4]]
        status = 'chapter 45/1 points 193376'
        if not np.all(rows[rows[:, 1] >= 692, 6:8] == (45, 1)):
            raise ValueError('unexpected EUR chapter')
    if modes[:, 1:3].tolist() != expected:
        raise ValueError(('unexpected EUR continuation', modes))
    if (status not in log or
            any(f'transition {frame} frame {frame} mode {mode} ' not in log
                for frame, mode in modes[:, 1:3])):
        raise ValueError('unexpected native continuation')

    if queue:
        check_queue(log, oracle)
        return

    def frames(path):
        return np.memmap(path, '<u2', 'r').reshape(-1, 2, 192, 256)

    host, win, ds = map(frames, (out/'host.rgb555', out/'win.rgb555', oracle/'screens.bin'))
    if len(host) != rows[-1, 1]+1 or len(win) != len(host) or len(ds) != len(rows):
        raise ValueError('incomplete display capture')
    for start in range(0, len(host), 32):
        if not np.array_equal(host[start:start+32], win[start:start+32]):
            raise ValueError(('native display mismatch', start))
    _, index, counts = np.unique(rows[:, 1], return_index=True, return_counts=True)
    single = index[counts == 1]
    equal = np.array([np.all(host[rows[i, 1]] == ds[i], axis=(1, 2)) for i in single])
    minima = {2:199, 6:1209, 4:1859, 8:2085, 52:836} if final else {2:201, 6:370, 4:622}
    for frame, mode in modes[:, 1:3]:
        mask = rows[single, 2] == mode
        both = equal[mask].all(axis=1)
        first = rows[single[mask][~both], 1]
        print('mode', mode, 'upper/lower', *equal[mask].sum(axis=0), 'pairs', both.sum(),
              '/', len(both), 'first difference', first[0] if first.size else None)
        if both.sum() < minima[mode]:
            raise ValueError(('mode display regression', mode, both.sum(), minima[mode]))
    exact = equal.all(axis=1).sum()
    print('both screens', exact, '/', len(single))
    required, total = (6188, 8057) if final else (1193, 1195)
    if len(single) != total or exact < required:
        raise ValueError('display regression')
    if not final:
        return ''.join(f'{keys.get(i, 0)}\n' for i in range(rows[-1, 1]+1))


def window(rom, source, out, inputs, verify):
    if not verify:
        out.mkdir()
        (out/'keys').write_text(inputs)
        env = dict(os.environ, GX_TEST_CLEAR_CONTINUE='1', GX_WINDOW_TRACE='1',
                   GX_MAP_KEYS='Z:'+str(out/'keys'))
        with (out/'window.log').open('xb') as log:
            subprocess.run(['wine', 'direct/win64/window-keys.exe', r'direct\win64\gx-duel.exe',
                            'Z:'+str(rom), 'Z:'+str(out/'window.bin'), 'Z:'+str(source), '--play'], env=env, stdout=log, check=True)
    lines = (out/'window.log').read_text().splitlines()
    samples = [line.split() for line in lines if line.startswith('opening ')]
    transitions = [(int(s[1]), int(s[7])) for prev, s in zip(samples, samples[1:])
                   if prev[7] != s[7]]
    if (transitions != [(2, 1), (489, 2), (693, 6), (1067, 4)]
            or [int(s[3]) for s in samples] != list(map(int, inputs.split()))
            or (out/'keys').read_text() != inputs
            or lines[-1] != 'Clear exit 0 frames 1692 mismatches 0 scenes 4'
            or (out/'window.bin').read_bytes() != source.read_bytes()):
        raise ValueError(('window continuation', transitions))
    print(lines[-1])


if __name__ == '__main__':
    rom, source, out = [Path(arg).resolve() for arg in sys.argv[1:4]]
    verify = '--verify' in sys.argv
    queue = '--queue' in sys.argv
    inputs = compare(rom, source, out, verify, queue or '--final' in sys.argv, queue)
    if '--window' in sys.argv and inputs:
        window(rom, source, Path(sys.argv[sys.argv.index('--window')+1]).resolve(), inputs, verify)
