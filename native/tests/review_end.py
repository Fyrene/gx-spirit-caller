"""Read end-phase tail call literals from the user's EUR overlay, offline."""
from pathlib import Path
from struct import unpack_from
import sys

sys.path.insert(0, str(Path(__file__).resolve().parents[1]))
from overlay_data import overlay


def verify(path, base, data):
    lines = path.read_text().splitlines()
    if len(lines) != 82:
        raise ValueError(f"{path}: incomplete trace")
    sets = [set(), set()]
    for i, line in enumerate(lines):
        player = i // 41
        entry, callee, a, b = line.split()
        addr = int(entry, 16)
        sets[player].add(addr)
        load, arg, branch, target, literal = unpack_from('<5I', data, addr-base)
        if load != 0xe59fc004 or branch != 0xe12fff1c:
            raise ValueError(f"{entry}: unknown tail call")
        if arg == 0xe59f0004 and target == 0x02263298:
            args = literal, 0
        elif arg == 0xe59f1004:
            args = player, literal
        elif arg >> 12 == 0xe3a01:
            rotation = (arg >> 8 & 15) * 2
            args = player, ((arg & 255) >> rotation |
                            (arg & 255) << (32-rotation)) & 0xffffffff
        else:
            raise ValueError(f"{entry}: unknown argument")
        if (int(callee, 16), int(a), int(b)) != (target, *args):
            raise ValueError(f"{entry}: {line} vs {target:08x} {args}")
    if len(sets[0]) != 41 or sets[0] != sets[1]:
        raise ValueError("coverage mismatch")
    print(path, "41 EUR tail calls x 2 players")


if __name__ == '__main__':
    rom, host, win = map(Path, sys.argv[1:])
    image = overlay(rom.read_bytes(), 2)
    for trace in host, win:
        verify(trace, *image)
