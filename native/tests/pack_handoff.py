"""Join private RPS state and contemporaneous metadata. No ROM or code edits."""
from pathlib import Path
import struct
import sys


def pack(snapshot, log, output):
    data = snapshot.read_bytes()
    if len(data) != 560:
        raise ValueError("expected an original RPS handoff")
    seed, player, first, second, starter = struct.unpack_from("<5I", data)
    if player > 1 or starter > 1:
        raise ValueError("bad player")
    setup = None
    looks = set()
    levels = []
    for row in log.read_bytes().splitlines():
        if row.startswith(b"duel-setup "):
            if setup:
                raise ValueError("ambiguous duel")
            setup = list(map(int, row.split()[2:]))
        if row.startswith(b"janken "):
            looks.add(int(row.split()[6]))
        if row.startswith(b"duel-stage "):
            levels.append(int(row.split()[3]))
    if not setup or len(looks) != 1 or setup[8:10] != [first, second]:
        raise ValueError("incompatible scene state")
    if setup[1] != 0:
        raise ValueError("only the opening single duel was verified")
    stage = levels[-1] if levels else -1
    meta = struct.pack("<4s6Ii", b"GXH1", setup[0], looks.pop(), *setup[3:7], stage)
    if output.resolve() in (snapshot.resolve(), log.resolve()):
        raise ValueError("keep source captures intact")
    output.write_bytes(data + meta)
    print(output, "counter", seed, "field", setup[0], "characters", *setup[3:5])


if __name__ == "__main__":
    pack(*(Path(arg) for arg in sys.argv[1:]))
