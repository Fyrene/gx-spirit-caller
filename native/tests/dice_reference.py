"""Private EUR reference from boot. Read RAM, send pad pulses, never write RAM."""
import ctypes
from pathlib import Path
import sys
import numpy as np
from door_reference import START, reference, walk_keys


def capture(rom, directory, third=False):
    out = directory.resolve()
    out.mkdir()
    keys = walk_keys()
    keys.update({i: 16 for i in range(42651, 42666)})
    keys.update({i: 64 for i in range(42690, 42697)})
    keys.update({42775: 1, 42785: 1})
    keys.update({i: 1 for i in range(43100, 44000, 90)})
    events = {START + t: (k, 0, 0, 0) for t, k in keys.items()}
    controls = [(350, 1), (480, 32), (500, 32), (520, 1), (570, 1), (820, 2),
                (865, 16), (900, 1), (2000, 1), (2140, 2), (2190, 16), (2240, 1),
                (2440, 1), (2490, 1), (2600, 1)]
    for line in Path(__file__).with_name('map-dice.txt').read_text().splitlines():
        at, key = map(int, line.split())
        controls.append((at, key))
    if third:
        for line in Path(__file__).with_name('map-third.txt').read_text().splitlines():
            at, key = map(int, line.split())
            if at <= controls[-1][0]:
                raise ValueError('non-increasing input')
            controls.append((at, key))
    rows, sent = [], []
    index = 0
    previous = -1

    def observe(tick, core):
        nonlocal index, previous
        t = tick - START
        if t < 44000:
            return
        ram = core.retro_get_memory_data(2)
        if not ram or core.retro_get_memory_size(2) < 0x2d3000:
            raise ValueError('missing EUR RAM')

        def word(addr):
            return ctypes.c_uint32.from_address(ram + addr).value

        if word(0x2d0f2c) != 2:
            return
        update = word(0x197434)
        if update < previous:
            raise ValueError('board counter reset')
        previous = update
        if index < len(controls) and update + 1 >= controls[index][0]:
            at, key = controls[index]
            events[tick + 1] = (key, 0, 0, 0)
            sent.append((at, key, t + 1, update))
            index += 1
        base = 0x2cf16c
        offsets = (0x1cf0, 0x1cf8, 0x1d48, 0x1d4c, 0x1d64, 0x1d5c,
                   12, 0, 0x868, 0x1d90, 0x1d98)
        rows.append((t, update, word(0x1040e4), *(word(base + off) for off in offsets),
                     word(base + 0x1db0) & 65535))

    limit = 60000 if third else 55000
    for tick, pixels, _ in reference.run(rom, START + limit, events, observe):
        if rows and rows[-1][0] == tick - START:
            update = rows[-1][1]
            if update in (354, 584, 1234, 1493, 2500, 2715, 3185, 8414, 8689, 9035, 9123,
                          11400, 12300, 12700, 13900, 14400, 15000):
                np.save(out / f'{update}-{tick - START}.npy', pixels)
    np.savetxt(out / 'states.txt', rows, fmt='%d')
    np.savetxt(out / 'inputs.txt', sent, fmt='%d')
    print(len(rows), len(sent), rows[-1])


if __name__ == '__main__':
    if len(sys.argv) not in (3, 4) or (len(sys.argv) == 4 and sys.argv[3] != '--third'):
        raise SystemExit('dice_reference.py ROM DIRECTORY [--third]')
    capture(sys.argv[1], Path(sys.argv[2]), len(sys.argv) == 4)
