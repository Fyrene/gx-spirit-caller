"""Compare the child window's actual keys and game state against the EUR recording."""
from pathlib import Path
import re
import sys

import numpy as np
from compare_dice import fields


def read_window(path):
    pending = None
    states, keys = [], []
    closed = False
    for line in path.read_text().splitlines():
        if line.startswith('tick '):
            if pending is not None:
                raise ValueError('missing board trace')
            pending = list(map(int, re.findall(r'-?\d+', line)))
        elif line.startswith('board ') and ' request ' in line:
            tick, pad, turn, side, phase, hand, a, b, battle, action = pending
            pending = None
            n, request, kind, reply, hp, foe, active, menu, card = map(int, re.findall(r'-?\d+', line))
            if n != len(states) + 1:
                raise ValueError(f'nonconsecutive board counter at window frame {tick}')
            states.append([turn, phase, menu, active, action, card, hand, hp, foe, request, kind, reply])
            if pad:
                keys.append((n, pad))
        elif line.startswith('window exit 0 pulses 42 '):
            closed = True
    if not closed or pending is not None or len(states) < 9600:
        raise ValueError('incomplete Win32 session')
    return np.array(states[:9600]), np.array(keys)


def compare(path, log):
    pc, keys = read_window(log)
    inputs = np.loadtxt(path / 'inputs.txt', dtype=int)
    if inputs.shape != (43, 4) or tuple(inputs[-1, :2]) != (9600, 0):
        raise ValueError('incomplete DS inputs')
    np.testing.assert_array_equal(inputs[:, 0], inputs[:, 3] + 1)
    np.testing.assert_array_equal(keys, inputs[:-1, :2])
    states = np.loadtxt(path / 'states.txt', dtype=int)
    _, indices = np.unique(states[:, 1], return_index=True)
    ds = states[indices]
    ds = ds[(ds[:, 1] > 0) & (ds[:, 1] <= len(pc))]
    # No system clock or RGB data in this trace. Keep the same first
    # physical sample per logical board update as compare_dice.py.
    diff = ds[:, 3:] != pc[ds[:, 1] - 1]
    print(len(keys), 'keys,', len(ds), 'shared updates,', (~diff.any(axis=1)).sum(), 'matching')
    for name, column in zip(fields[1:], diff.T, strict=True):
        if column.any():
            print(name, column.sum(), 'first', ds[np.flatnonzero(column)[0], 1])
    for tick in (8414, 8689, 9035, 9123):
        np.testing.assert_array_equal(ds[ds[:, 1] == tick, 3:], pc[tick-1:tick])


if __name__ == '__main__':
    compare(*map(Path, sys.argv[1:]))
