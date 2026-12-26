"""Compare the end of the actual EUR story script after WaitText."""
from pathlib import Path
import sys
import struct
sys.path.insert(0, str(Path(__file__).resolve().parents[1]))
from prepare import read_file, unpack
from overlay_data import backwards, overlay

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

# Derive the expected pixels independently from the monochrome NitroFS sheet.
sheet = unpack(read_file(rom, "LCFont/lc_latin12.LZbin"))
ink = {(6 + x, 2 + y) for y in range(12) for x in range(8)
       if sheet[ord("A") * 12 + y] & (128 >> x)}
if not ink:
    raise ValueError("Empty glyph")
outline = {(x + dx, y + dy) for x, y in ink for dx in (-1, 0, 1) for dy in (-1, 0, 1)}
tiles = bytearray(128)
for x, y in outline:
    offset = ((y // 8) * 2 + x // 8) * 32 + y % 8 * 4 + x % 8 // 2
    tiles[offset] |= (15 if (x, y) in ink else 5) << (4 * (x % 2))

previous = None
# Independently walk the six EUR BGDT files. Island hit testing returns
# the remaining byte after the nibble shift, then GetTouchedSpot masks it.
base, data = overlay(rom, 11)
hits = []
for area, name in enumerate(("Area", "Tyuou", "Nisi", "Minami", "Higasi", "Kita")):
    width, height = struct.unpack_from("<BB", data, 0x021d2fc8 - base + 2 * area)
    raw = unpack(read_file(rom, f"Map/{name}_Atari.LZ5bg", ignore_case=True))
    block = raw.index(b"BGDT")
    step = raw[block + 10]
    tiles_start = block + 28 + ((struct.unpack_from("<I", raw, block + 12)[0] + 3) & ~3)
    digest = 2166136261
    for y in range(8 * height):
        for x in range(8 * width):
            entry = block + 28 + step * ((y // 8) * (64 if area else 32) + x // 8)
            tile = struct.unpack_from("<H", raw, entry)[0] & 1023
            pixel = tile * 64 + y % 8 * 8 + x % 8
            value = raw[tiles_start + pixel] if area else raw[tiles_start + pixel // 2] >> (4 * (pixel % 2))
            digest = ((digest ^ value) * 16777619) & 0xffffffff
    hits.append(f"hit {area} {digest:08x}")

pictures = []
places = []
if data[0x021d12bc - base:0x021d12c0 - base] != bytes.fromhex("1e ff 2f e1"):
    raise ValueError("Unexpected EUR per-person hook")
for area in range(1, 6):
    start = 0x021d3188 - base + (area - 1) * 16
    for spot, pic in enumerate(data[start:start + 16], 1):
        if pic:
            pictures.append(("picture", area, spot, pic))
    record = 0x021d334a - base + (area - 1) * 114
    for i in range(data[record]):
        centre = struct.unpack_from("<HH", data, record + 42 + 4 * i)
        entrance = struct.unpack_from("<HH", data, record + 82 + 4 * i)
        places.append((area, i, data[record + 1 + i], *centre, *entrance))
    for colour in data[record + 74:record + 74 + data[record]]:
        pic = data[0x021d305f - base + area * 8 + (colour & 15)]
        pictures.append(("building", area, colour, pic))

island = []
for source in range(5):
    for target in range(5):
        if source == target:
            continue
        index = source * 5 + target
        distance = struct.unpack_from("<i", data, 0x021d31d8 - base + index * 4)[0]
        sections = struct.unpack_from("<5b", data, 0x021d323c - base + index * 5)
        points = []
        for section in sections:
            if not section:
                break
            offset = 0x021d32ba - base + (abs(section) - 1) * 24
            segment = []
            for x, y in struct.iter_unpack("<hh", data[offset:offset + 24]):
                if x == -1:
                    break
                segment.append((x, y))
            if section < 0:
                segment.reverse()
            if points and points[-1] != segment[0]:
                raise ValueError("Disconnected island route")
            points.extend(segment[1:] if points else segment)
        island.append([source + 1, target + 1, distance, *(v for point in points for v in point)])

walks = None
start, _, arm_base, size = struct.unpack_from("<4I", rom, 32)
packed = rom[start:start + size]
arm = backwards(packed, size + struct.unpack_from("<I", packed, size - 4)[0])
schedule = arm[0x020b6ec4 - arm_base:0x020be6c4 - arm_base]
if data[0x021d18b0 - base:0x021d18b4 - base] != bytes.fromhex("1e ff 2f e1"):
    raise ValueError("EUR VBlank tail no longer returns immediately")

first_schedule = None
for path in sys.argv[3:]:
    samples = [r.split()[1:] for r in Path(path).read_text().splitlines() if r.startswith("schedule ")]
    if first_schedule is not None and samples != first_schedule:
        raise ValueError("Different placements on the two hosts")
    first_schedule = samples
    if len(samples) != 8 * 2 * 16:
        raise ValueError("incomplete schedule coverage")
    for i, row in enumerate(samples):
        phase, weekend, slot, score = map(int, row[:4])
        if (phase, weekend, slot) != (i // 32, i // 16 % 2, i % 16):
            raise ValueError(row)
        for pair in row[4:]:
            person, area = map(int, pair.split("/"))
            at = ((phase * 96 + person) * 2 + weekend) * 20
            first, last = struct.unpack_from("<hh", schedule, at)
            if not first <= score <= last or schedule[at + 4 + slot] != area:
                raise ValueError((i, pair, score, first, last))
    print(path, "256 schedule cases verified against EUR tables")
    actual_walks = [tuple(map(int, line.split()[1:])) for line in Path(path).read_text().splitlines()
                    if line.startswith("walk ")]
    if len(actual_walks) != 25 or (walks is not None and walks != actual_walks):
        raise ValueError("Movement duration or time cost differs across targets")
    for (_, target, distance, *_), (view, area, frames, cost) in zip(island, actual_walks[:20], strict=True):
        if view or area != target or cost != distance * 255 // (3072 * 4096) or not 0 < frames <= 512:
            raise ValueError("Island movement disagrees with EUR travel cost")
    walks = actual_walks
    print(path, len(walks), "complete movements including the area paths")
    routes = [list(map(int, line.split()[1:])) for line in Path(path).read_text().splitlines()
              if line.startswith("island ")]
    if routes != island:
        raise ValueError("Island route coordinates or distance differ from EUR")
    print(path, len(island), "directed island routes verified")
    actual_places = [tuple(map(int, line.split()[1:])) for line in Path(path).read_text().splitlines()
                     if line.startswith("place ")]
    if actual_places != places:
        raise ValueError((path, actual_places, places))
    print(path, len(places), "EUR place IDs, centres and entrances verified")
    actual_pics = [(k, int(a), int(s), int(p)) for k, a, s, p in
                   (line.split() for line in Path(path).read_text().splitlines()
                    if line.startswith(("picture ", "building ")))]
    if sorted(actual_pics) != sorted(pictures):
        raise ValueError((path, actual_pics, pictures))
    print(path, len(pictures), "EUR spot and place pictures verified")
    actual_hits = [s for s in Path(path).read_text().splitlines() if s.startswith("hit ")]
    if actual_hits != hits:
        raise ValueError((path, actual_hits, hits))
    print(path, "six EUR hit maps verified")
    glyphs = [r[5:] for r in Path(path).read_text().splitlines() if r.startswith("mono ")]
    if glyphs != [tiles.hex()]:
        raise ValueError((path, glyphs, tiles.hex()))
    print(path, "outlined LC12 glyph verified")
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
