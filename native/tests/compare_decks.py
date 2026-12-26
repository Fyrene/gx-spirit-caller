"""Check the x64 deck reader against EUR ARM9 metadata and raw NitroFS files."""
from pathlib import Path
import struct
import sys

sys.path.insert(0, str(Path(__file__).resolve().parents[1]))
from overlay_data import backwards
from prepare import read_file


def check(rom, actual):
    start, _, base, size = struct.unpack_from('<4I', rom, 32)
    arm = rom[start:start + size]
    image = backwards(arm, size + struct.unpack_from('<I', arm, size - 4)[0])
    files = set(read_file(rom, 'deck', listing=True))
    lookup = read_file(rom, 'bin/GAME_Indx_F.bin')
    missing = []
    pos = 0
    for i in range(1, 145):
        ptr, person, name, level, _ = struct.unpack_from('<I4H', image, 0x020b52d0 + 12*i - base)
        path = image[ptr-base:ptr-base+32].split(b'\0', 1)[0]
        offset, = struct.unpack_from('<I', lookup, (0x8ca + name)*4)
        duelist = image[0x020be6c4 + person - base]
        if duelist == 0x49:  # Initial calendar, Duelist_GetForPerson.
            duelist = 0x2d
        present = path[5:].decode('ascii') in files
        expected = struct.pack('<32s4I', path, level, offset, duelist, present)
        if present:
            raw = read_file(rom, path.decode('ascii'))
            p = 8
            parts = []
            for count in (80, 31, 15):
                n, = struct.unpack_from('<H', raw, p)
                p += 2
                if n > count:
                    raise ValueError((i, n))
                parts.append((n, raw[p:p+n*2].ljust(count*2, b'\0')))
                p += n*2
            if p != len(raw):
                raise ValueError(i)
            main, extra, side = parts
            expected += struct.pack('<3I', main[0], side[0], extra[0]) + main[1] + side[1] + extra[1]
        else:
            missing.append((i, path))
        if actual[pos:pos+len(expected)] != expected:
            raise ValueError((i, path, actual[pos:pos+48], expected[:48]))
        pos += len(expected)
    if pos != len(actual) or missing != [(i, b'deck/011.ydc') for i in (56, 99, 105)]:
        raise ValueError((pos, len(actual), missing))
    print('EUR 144 deck rows, 141 complete decks, 3 unavailable files reported correctly')


if __name__ == '__main__':
    check(*(Path(arg).read_bytes() for arg in sys.argv[1:]))
