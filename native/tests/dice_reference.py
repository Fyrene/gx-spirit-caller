"""Private EUR reference from boot. Read RAM, send pad pulses, never write RAM."""
import ctypes
from pathlib import Path
import sys
import numpy as np
from door_reference import START, reference, walk_keys


def capture(rom, directory, third=False, flip=False, result=False, late=False, held=False, home=False):
    flip = flip or result
    out = directory.resolve()
    out.mkdir()
    if home:
        from save_reference import SaveTrace
        trace = SaveTrace(out)
        keys_after = {}
        for line in Path(__file__).with_name('return-room.txt').read_text().splitlines():
            at, key = map(int, line.split())
            keys_after[90275 + at] = key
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
    extra = ['map-third.txt'] if third or flip else []
    if flip:
        extra.append('map-flip.txt')
    if result:
        extra.append('map-result.txt')
    for name in extra:
        for line in Path(__file__).with_name(name).read_text().splitlines():
            at, key = map(int, line.split())
            if at <= controls[-1][0]:
                raise ValueError('non-increasing input')
            if late and name == 'map-result.txt' and at == 40000:
                assert key == 2
                at += 5
            if name != 'map-result.txt' or key:
                controls.append((at, key))
    rows, sent = [], []
    flips = []
    returns = []
    samples = []
    holds = []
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

        if result and t >= 74000:
            # EUR gKeys + 0x50 aliases SharedState + 0xb50. Snapshot
            # after physical display ticks, including duplicate counters.
            address = 0x104bac + 0x50
            keys = [ctypes.c_uint16.from_address(ram + address + 2*i).value
                    for i in range(7)]
            samples.append((t, word(0x197434), word(0x1040e4), *keys))
            if t % 1000 == 0:
                print('pad trace', t, len(samples), flush=True)

        if result and t >= 87000:
            shared, save = 0x1040ac, 0x104f4c
            mode = word(shared + 0xb64)
            returns.append((t, word(shared + 0x38), mode, word(shared + 0xb6c),
                            word(shared + 0xb9c), word(shared + 0xba0),
                            word(shared + 0x3c), word(shared + 0x40), word(shared + 0x44),
                            word(save + 0xa38), word(save + 0x8dc), word(shared + 0xc38),
                            word(0x2d0f2c), word(0x197434), word(0x2cf16c + 0x1d18)))
            if home and word(shared + 0x38) >= 90274:
                trace.observe(t, core)
                key = keys_after.pop(word(shared + 0x38) + 1, None)
                if key is not None:
                    events[tick + 1] = (key, 0, 0, 0)
            if mode != 52:
                return
        if word(0x2d0f2c) != 2:
            return
        update = word(0x197434)
        if update < previous:
            raise ValueError('board counter reset')
        previous = update
        if index < len(controls) and update + 1 >= controls[index][0]:
            at, key = controls[index]
            events[tick + 1] = (key, 0, 0, 0)
            if held and at > 30000:
                # A separate physical-duration experiment. Never change the
                # start of the pulse or infer acceptance from the pad event.
                for delta in (1, 2):
                    events[tick + 1 + delta] = (key, 0, 0, 0)
                    holds.append((at + delta, key, t + 1 + delta))
            sent.append((at, key, t + 1, update))
            index += 1
        base = 0x2cf16c
        offsets = (0x1cf0, 0x1cf8, 0x1d48, 0x1d4c, 0x1d64, 0x1d5c,
                   12, 0, 0x868, 0x1d90, 0x1d98)
        rows.append((t, update, word(0x1040e4), *(word(base + off) for off in offsets),
                     word(base + 0x1db0) & 65535))
        if flip and update > 15000:
            def slot(side, index):
                offset = base + side * 0x868 + 0x30 + index * 20
                return word(offset) & 8191, word(offset + 8) & 65535

            def grave(side, card):
                player = base + side * 0x868
                n = word(player + 20)
                if n > 110:
                    raise ValueError('bad grave length')
                return sum((word(player + 0x418 + i * 4) & 8191) == card for i in range(n))

            queue = 0x2ce288
            primary, secondary = word(queue + 0x490), word(queue + 0x480)
            flips.append((t, update, *slot(0, 2), *slot(1, 2), *slot(1, 3),
                          grave(0, 4507), grave(1, 4768), primary, secondary,
                          word(queue) if primary else 0, word(queue + 0x300) if secondary else 0))

    limit = 93000 if result else 75000 if flip else 60000 if third else 55000
    map_clocks, map_frames = [], []
    backup = out / 'device.bin' if home else None
    for tick, pixels, _ in reference.run(rom, START + limit, events, observe, backup_output=backup):
        if home and trace.rows:
            clock = trace.rows[-1][1]
            if 90275 <= clock <= 91400 and (clock - 90275) % 25 == 0:
                target = out / f'camp-{clock}.npy'
                if not target.exists():
                    np.save(target, pixels)
        if held and returns and returns[-1][2] == 4:
            clock = returns[-1][1]
            if 90155 <= clock <= 90274 and (not map_clocks or clock != map_clocks[-1]):
                map_clocks.append(clock)
                map_frames.append(pixels.copy())
        if rows and rows[-1][0] == tick - START:
            update = rows[-1][1]
            if update in (354, 584, 1234, 1493, 2500, 2715, 3185, 8414, 8689, 9035, 9123,
                          11400, 12300, 12700, 13900, 14400, 15000,
                          27400, 28700, 29200, 29400, 29600, 30000):
                np.save(out / f'{update}-{tick - START}.npy', pixels)
    if held:
        np.testing.assert_array_equal(map_clocks, np.arange(90155, 90275))
        np.savez(out / 'return.npz', clocks=map_clocks, pixels=map_frames)
    np.savetxt(out / 'states.txt', rows, fmt='%d')
    np.savetxt(out / 'inputs.txt', sent, fmt='%d')
    if flip:
        np.savetxt(out / 'flip.txt', flips, fmt='%d')
    if result:
        if held:
            np.savetxt(out / 'holds.txt', holds, fmt='%d')
        np.savetxt(out / 'return.txt', returns, fmt='%d')
        np.savetxt(out / 'keys.txt', samples, fmt='%d')
    print(len(rows), len(sent), rows[-1])
    if home:
        trace.finish()


if __name__ == '__main__':
    option = sys.argv[3:]
    if option == ['--home']:
        capture(sys.argv[1], Path(sys.argv[2]), result=True, held=True, home=True)
        sys.exit(0)
    if len(sys.argv) < 3 or option not in ([], ['--third'], ['--flip'], ['--result'], ['--late'], ['--held']):
        raise SystemExit('dice_reference.py ROM DIRECTORY [--third|--flip|--result|--late|--held]')
    capture(sys.argv[1], Path(sys.argv[2]), option == ['--third'], option == ['--flip'],
            option in (['--result'], ['--late'], ['--held']), option == ['--late'], option == ['--held'])
