"""Private EUR map input and independent outputs, using the duel opening route."""
import ctypes
from pathlib import Path
import sys
import numpy as np
from door_reference import START, reference, walk_keys


def opening_keys():
    keys = walk_keys()
    keys.update({i: 16 for i in range(42651, 42666)})
    keys.update({i: 64 for i in range(42690, 42697)})
    keys.update({42775: 1, 42785: 1})
    keys.update({i: 1 for i in range(43100, 44000, 90)})
    return keys


def capture(rom, out):
    out.mkdir(parents=True, exist_ok=False)
    keys = opening_keys()
    events = {START + t: (k, 0, 0, 0) for t, k in keys.items()}
    entry = full_entry = None
    rows, images, samples = [], [], []
    last = None

    def observe(tick, core):
        nonlocal last, entry, full_entry
        t = tick - START
        if t < 19000:
            return
        ram = core.retro_get_memory_data(2)
        if not ram or core.retro_get_memory_size(2) < 0x1d4800:
            raise ValueError("Missing EUR main memory")
        shared, save, work = 0x1040ac, 0x104f4c, 0x1d403c

        def word(addr):
            return ctypes.c_uint32.from_address(ram + addr).value

        def block(addr, n):
            return ctypes.string_at(ram + addr, n)

        mode, step = word(shared + 0xb64), word(shared + 0xb6c)
        if last != (mode, step):
            print(t, mode, step, flush=True)
            last = mode, step
        if mode != 4:
            return
        if step == 0:
            # Only serialized data and scalars, never an overlay's live objects.
            entry = (b'GXM1' + block(shared + 0x30, 28) + block(0x102aa0, 4)
                     + block(0x102c64, 20) + block(save, 0xc24))
            # Keep the complete pre-encounter player image for save comparisons.
            full_entry = b'GXM2' + entry[4:56] + block(save, 0x1b0c)
            rows.clear()
            samples.clear()
            images.clear()
        a, b = word(work + 0x268), word(work + 0x274)
        rows.append((t, keys.get(t, 0), word(shared + 0x38), step, word(work + 0x264),
                     a & 15, a >> 5 & 15, a >> 9 & 15, a >> 13 & 15,
                     b >> 9 & 15, b >> 13 & 255, b >> 21 & 255,
                     word(work + 0x21c), word(work + 0x220),
                     word(work + 0x230), word(work + 0x234),
                     word(work + 0x1fc), word(work + 0x200), word(save + 0x820),
                     word(0x102c64), word(0x102c68)))

    for tick, image, _ in reference.run(rom, START + 43410, events, observe):
        t = tick - START
        if rows and rows[-1][0] == t and (len(rows) < 60 or t >= 42500 or t % 100 == 0):
            samples.append(t)
            images.append(image.copy())
    if not entry or rows[-1][0] != 43408:
        raise ValueError("Missing normal map entry or exit")
    (out / 'map.bin').write_bytes(entry)
    (out / 'map-full.bin').write_bytes(full_entry)
    np.savetxt(out / 'map.txt', np.asarray(rows, dtype=np.int64), fmt='%d')
    np.savez_compressed(out / 'frames.npz', ticks=samples, frames=images)
    print('Map', len(rows), 'updates,', len(samples), 'pairs')


if __name__ == '__main__':
    capture(Path(sys.argv[1]), Path(sys.argv[2]))
