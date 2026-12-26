"""Compare the end of the actual EUR story script after WaitText."""
from pathlib import Path
import sys
import struct
sys.path.insert(0, str(Path(__file__).resolve().parents[1]))
from prepare import read_file, unpack

root = Path(sys.argv[1])
rows = []
for line in (root / "story.txt").read_text().splitlines():
    tick, digest, *state = line.split()
    if 43372 <= int(tick) <= 43388:
        if digest != "dd5fa98efdd395a517f6eee6a6aa108adab046dea3503a0d26565d6c6dfb65d2":
            raise ValueError("Unexpected EUR script")
        sp, pc, scene, place, _, _, _, x, y, _, move = map(int, state)
        opponent = (root / "before-command.bin").read_bytes()[56]
        rows.append([int(tick), sp, pc, scene, (place >> 8) & 255, opponent, x, y, move & 255])
if len(rows) != 17:
    raise ValueError("Incomplete EUR command trace")
rom = Path(sys.argv[2]).read_bytes()
grids = []
for name in ("Tyuou", "Nisi", "Minami", "Higasi", "Kita"):
    suffix = "_2" if name == "Nisi" else ""
    data = unpack(read_file(rom, f"Map/{name}_ArukiAtari{suffix}.LZ5bg"))
    start = data.index(b"BGDT") + 28
    digest = 2166136261
    for value in struct.unpack_from("<1024H", data, start):
        digest = (digest ^ (value & 15)) * 16777619 & 0xffffffff
    grids.append(f"{digest:08x}")

previous = None
for path in sys.argv[3:]:
    routes = [r.split() for r in Path(path).read_text().splitlines() if r.startswith("grid ")]
    if [r[2] for r in routes] != grids or any(r[5] != "1" for r in routes):
        raise ValueError((path, routes, grids))
    if previous is not None and previous != routes:
        raise ValueError("Different route outcomes across targets")
    previous = routes
    print(path, "five EUR terrain hashes and five connected routes verified")
    actual = [list(map(int, r.split())) for r in Path(path).read_text().splitlines() if r.startswith("433")]
    for expected, got in zip(rows, actual, strict=True):
        if expected != got:
            raise ValueError((path, expected, got))
    print(path, len(rows), "script and portrait updates match")
