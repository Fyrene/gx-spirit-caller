"""Replay two ordinary losses against disposable EUR saves and the native game."""
from pathlib import Path
import os
import subprocess
import sys
import numpy as np
from opening_campaign import play


def physical(titan):
    if titan:
        keys = {40: 1, 112: 1, 523: 16, 553: 1, 858: 2, 990: 64, 1030: 1, 1060: 1}
        keys.update(dict.fromkeys(range(1665, 1668), 144))
        keys.update(dict.fromkeys(range(1668, 1707), 16))
        # Advance the dialogue and choose a hand on the physical DS clock.
        keys.update(dict.fromkeys([
            1787, 1807, 2068, 2148, 2228, 2309, 2390, 2470, 2551, 2631, 2711, 2791,
            2872, 2953, 3033, 3114, 3194, 3274, 3354, 3434, 3514, 3594, 3675, 3756,
            3836, 3916, 3996, 4076, 4156, 4236, 4316, 4396, 4476, 4556, 4637, 4718,
            4799, 4879, 4960, 5042, 5122, 5203, 5284, 5364, 5446, 5526, 5607, 5687,
            5769, 5849, 5929, 6009, 6090, 6170, 6252, 6332, 6413, 6493, 6575, 6655,
            6735, 6815, 6924, 7004, 7084, 7164, 7244, 7324, 7404, 7484, 7614, 7696,
            7776, 7856, 7936], 1))
        for start in (8676, 10176, 13376, 16576, 19776, 22976):
            for delay, key in ((0, 1), (200, 2), (260, 16), (320, 16), (380, 1), (800, 1)):
                keys.update(dict.fromkeys(range(start+delay, start+delay+3), key))
        count = 24500
    else:
        # Sleep, attend class and remove one card from the temporary deck.
        keys = {40: 1, 110: 1, 510: 16, 540: 16, 556: 1, 630: 128, 659: 1, 754: 1,
                2060: 16, 2090: 1, 3358: 1, 3418: 1, 3658: 2}
        keys.update(dict.fromkeys(range(862, 1562, 90), 1))
        keys.update(dict.fromkeys(range(2280, 3190, 72), 1))
        keys.update(dict.fromkeys(range(3738, 4210, 24), 1))
        keys.update(dict.fromkeys(range(4310, 10110, 82), 1))
        keys.update(dict.fromkeys(range(10222, 10500, 82), 1))
        keys.update(dict.fromkeys(range(22800, 28300, 82), 1))
        count = 28600
    return [keys.get(i, 0) for i in range(count)]


def game_over(rows, oracle, native):
    # During loads the same counter can be sampled more than once.
    # Require every physical DS sample to match, even on a repeated tick.
    def frames(path):
        return np.memmap(path, '<u2', 'r').reshape(-1, 2, 192, 256)
    ds = frames(oracle/'screens.bin')
    samples = np.flatnonzero(rows[:, 2] == 36)
    ticks, counts = np.unique(rows[samples, 1], return_counts=True)
    if len(ds) != len(rows) or len(samples) != 949 or len(ticks) != 944:
        raise ValueError('incomplete Titan Game Over capture')
    logos = np.flatnonzero((rows[:, 2] == 1) & (rows[:, 1] > 20094))
    if len(logos) != 489 or not np.array_equal(np.unique(rows[logos, 1]), np.arange(21038, 21525)):
        raise ValueError('incomplete logo capture')
    for target in ('host', 'win'):
        pc = frames(native/(target+'.rgb555'))
        if len(pc) != rows[-1, 1]+1:
            raise ValueError((target, 'incomplete replay'))
        for i in np.r_[samples, logos]:
            tick = rows[i, 1]
            diff = (pc[tick] != ds[i]).sum(axis=(1, 2))
            if diff.any():
                raise ValueError((target, 'mode', rows[i, 2], rows[i, 0], tick, diff.tolist()))
        print(target, 'Game Over pairs', len(samples), 'including', sum(counts == 1), 'single ticks, logo pairs', len(logos))


def compare(rom, source, out, native, titan, verify, pixels=False):
    if pixels and not titan:
        raise ValueError('Game Over requires the Titan route')
    original = source.read_bytes()
    pads = physical(titan)
    oracle = out/'eur'
    if not verify:
        out.mkdir()
        (out/'pads').write_text(''.join(f'{v}\n' for v in pads))
        script = Path(__file__).resolve().with_name('mail_reference.py')
        subprocess.run([sys.executable, '-B', script, rom, source, out/'pads', oracle, '--story'],
                       cwd=script.parents[1], check=True)
    if list(map(int, (out/'pads').read_text().split())) != pads:
        raise ValueError('different physical inputs')
    rows = np.loadtxt(oracle/'rows.txt', dtype=np.int64)
    keys = {}
    for (tick, frame, *_), pad in zip(rows[7:], pads, strict=True):
        # A held key can appear twice in one iteration. Reject conflicting buttons.
        if pad and keys.setdefault(int(frame), pad) != pad:
            raise ValueError(('conflicting input', tick))
    if not verify:
        native.mkdir()
        os.environ.update(GX_TEST_BOOT='1', GX_TEST_DECK='1', GX_TEST_COMMANDS='1', GX_TEST_SCHEDULE='1')
        for target in ('host', 'win'):
            play(rom, native, target, keys, int(rows[-1, 1])+1, source, frames=pixels)
    for path in (source, oracle/'device.bin', native/'host.bin', native/'win.bin'):
        if path.read_bytes() != original:
            raise ValueError('unexpected save change')
    log = (native/'host.log').read_text()
    if log != (native/'win.log').read_text() or 'fixture ' in log or ' LP 0/' not in log:
        raise ValueError('expected identical unassisted losses')
    modes = rows[np.r_[True, np.diff(rows[:, 2]) != 0], 1:3]
    if titan:
        expected = [(7251, 52), (19091, 4), (20094, 36), (21038, 1), (21525, 2), (23329, 6)]
        transitions = [(7251, 52), (20094, 36), (21038, 1), (21525, 2), (23329, 6)]
        chapter, deck, handoff = (13, 4), 40, 19069
    else:
        expected = [(10042, 52), (24620, 4), (24993, 6), (25583, 4), (27143, 12)]
        transitions = [(3655, 12), (10042, 52), (24911, 6), (25501, 4), (27061, 12)]
        chapter, deck, handoff = (14, 3), 42, 24579
    if (modes[-len(expected):].tolist() != [list(pair) for pair in expected]
            or tuple(rows[-1, 6:8]) != chapter
            or f'chapter {chapter[0]}/{chapter[1]} points' not in log
            or f'battle-deck 1 {deck} ' not in log or f'campaign {handoff} mode 4' not in log
            or any(f'transition {t} frame {t} mode {mode} ' not in log for t, mode in transitions)):
        raise ValueError('unexpected deck, destination or transition timing')
    if pixels:
        game_over(rows, oracle, native)
    print('EUR', expected, 'native', transitions, 'unchanged save', chapter)


if __name__ == '__main__':
    compare(*(Path(p).resolve() for p in sys.argv[1:5]),
            '--titan' in sys.argv, '--verify' in sys.argv, '--pixels' in sys.argv)
