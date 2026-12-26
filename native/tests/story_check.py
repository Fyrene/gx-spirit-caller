"""Compare the end of the actual EUR story script after WaitText."""
from pathlib import Path
import sys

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
for path in sys.argv[2:]:
    actual = [list(map(int, r.split())) for r in Path(path).read_text().splitlines() if r.startswith("433")]
    for expected, got in zip(rows, actual, strict=True):
        if expected != got:
            raise ValueError((path, expected, got))
    print(path, len(rows), "script and portrait updates match")
