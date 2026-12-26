"""Private EUR oracle. Snapshot the first save in the room from an empty device."""
import ctypes
from pathlib import Path
import sys
import numpy as np
from door_reference import START, door_keys, reference


class SaveTrace:
    def __init__(self, out):
        self.out = out.resolve()
        self.rows = []
        self.previous = None

    def observe(self, t, core):
        ram = core.retro_get_memory_data(2)
        if not ram or core.retro_get_memory_size(2) < 0x1d4800:
            raise ValueError('missing EUR memory')
        def word(addr):
            return ctypes.c_uint32.from_address(ram + addr).value
        mode = word(0x1040ac + 0xb64)
        step = word(0x1040ac + 0xb6c)
        room = 0x1cc6dc
        sequence = word(0xc3f50)
        slot = word(0x104f48)
        row = (t, word(0x1040e4), mode, step,
               (word(room + 0x168) >> 16) & 255 if mode == 6 else -1,
               word(room + 0x160) & 15 if mode == 6 else -1,
               word(0x1c9be8), word(0x104f3c), sequence, slot, word(0x104f40))
        if not self.rows or row[2:] != self.rows[-1][2:]:
            print('EUR', *row, flush=True)
        self.rows.append(row)
        current = (sequence, slot)
        if self.previous is not None and current != self.previous:
            with (self.out / f'image-{t}.bin').open('xb') as f:
                f.write(ctypes.string_at(ram + 0x104f4c, 0x1b0c))
        self.previous = current

    def finish(self):
        np.savetxt(self.out / 'save.txt', self.rows, fmt='%d')
        if not self.rows or self.rows[-1][8] != self.rows[0][8] + 1:
            raise ValueError('expected one real save')


def capture(rom, directory):
    out = directory.resolve()
    out.mkdir()
    trace = SaveTrace(out)
    keys = {t: key for t, key in door_keys().items() if t < 25000}
    keys.update({25000: 16, 25016: 16, 25032: 1, 25124: 1, 25200: 1,
                 25280: 1, 25340: 1, 25410: 1, 25500: 1})
    events = {START + t: (key, 0, 0, 0) for t, key in keys.items()}

    def observe(tick, core):
        if tick >= START + 24998:
            trace.observe(tick - START, core)

    for _ in reference.run(rom, START + 25600, events, observe,
                           backup_output=out / 'device.bin'):
        pass
    trace.finish()


if __name__ == '__main__':
    capture(sys.argv[1], Path(sys.argv[2]))
