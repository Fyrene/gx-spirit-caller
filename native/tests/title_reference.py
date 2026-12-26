"""Private EUR replay from a fresh device. Do not copy pixels into native input."""
import ctypes
from pathlib import Path
import sys
import numpy as np
from compare import CASES, START, reference

def capture(rom, out, case):
    out.mkdir(exist_ok=False)
    count, keys = CASES[case]
    events = {START + t: (key, 0, 0, 0) for t, key in keys.items()}
    rows, images = [], []
    def observe(tick, core):
        if not START - 10 <= tick < START + count:
            return
        ram = core.retro_get_memory_data(2)
        if not ram or core.retro_get_memory_size(2) < 0x1c9bec:
            raise ValueError("Missing EUR memory")
        def read(off):
            return ctypes.c_uint32.from_address(ram + off).value
        row = (tick - START, *(read(0x1040ac + off) for off in (0x38, 0xb64, 0xb6c, 0x3c)),
               read(0x104f4c), read(0x104f4c + 0xb1c), read(0x1c8c40 + 0xfa8))
        if not rows or row[2:5] != rows[-1][2:5] or row[6] != rows[-1][6]:
            print(*row, flush=True)
            with (out / f"save-{row[0]}.bin").open("xb") as target:
                target.write(ctypes.string_at(ram + 0x104f4c, 0x1b0c))
        rows.append(row)
    for tick, image, _ in reference.run(rom, START + count, events, observe):
        if START <= tick < START + count:
            images.append(image.copy())
    np.save(out / "rows.npy", rows)
    np.save(out / "screens.npy", images)

if __name__ == "__main__":
    capture(Path(sys.argv[1]).resolve(), Path(sys.argv[2]).resolve(), sys.argv[3])
