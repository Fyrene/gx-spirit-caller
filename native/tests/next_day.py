"""Audit commands in private EUR scripts and test the bed-to-next-day route."""
from collections import Counter, defaultdict
import hashlib
from pathlib import Path
import re
import struct
import sys
from opening_campaign import CASES, play

root = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(root))
from overlay_data import overlay
from prepare import read_file


def audit(rom):
    data = rom.read_bytes()
    expected = (root.parent / "gx-spirit-caller_eur.sha1").read_text().split()[0]
    if hashlib.sha1(data).hexdigest() != expected:
        raise ValueError("Expected the original EUR ROM")
    base, scene = overlay(data, 0)
    source = (root / "pc/story_commands.c").read_text()
    table, calls = source.split("calls[COMMANDS] = {")
    names = {int(i): (name, int(argc)) for i, name, argc in
             re.findall(r'\[(\d+)\] = \{"(\w+)", (\d+)\}', table)}
    bound = set(map(int, re.findall(r'\[(\d+)\] = \w+', calls)))
    scripts = [n for n in read_file(data, "BSC", True) if n.lower().endswith(".bysc")]
    used = Counter()
    modes = defaultdict(set)
    for path in scripts:
        code = read_file(data, "BSC/"+path)
        previous = None
        for op, value, index in struct.iter_unpack("<iii", code):
            if op in (5, 6):
                used[index] += 1
                if index == 45:
                    modes[previous].add(path)
                name, argc = struct.unpack_from("<256sI", scene, 0x021b69c4-base+260*index)
                if index not in bound or names.get(index) != (name.split(b"\0")[0].decode(), argc):
                    raise ValueError((path, index))
            previous = value if op == 0 else None
    print(len(scripts), "scripts,", len(used), "distinct command names and arities")
    return used, bound, modes


def sleep(rom, out, source):
    out.mkdir(exist_ok=False)
    original = source.read_bytes()
    keys = dict(CASES["skip"][1])
    keys.update({510:16, 526:16, 542:1, 616:128, 645:1})
    keys.update({t:1 for t in range(740, 4980, 90)})
    keys[5150] = 2  # Leave the Academy using B.
    traces = []
    for target in ("host", "win"):
        play(rom, out, target, keys, 5500, source)
        lines = (out / (target+".log")).read_text().splitlines()
        for event in ("calendar 203 day 1 time 229 pack 0/0 CRC eec9bca8",
                      "calendar 787 day 2 time 0 pack 4/50 CRC 29f66c23",
                      "transition 1588 frame 1595 mode 4 stage 0 first 0",
                      "transition 4976 frame 4983 mode 8 stage 0 first 0",
                      "transition 5180 frame 5187 mode 4 stage 0 first 0",
                      "backup name DeSmuMa looks 52008442 chapter 3/2 points 513"):
            if event not in lines:
                raise ValueError((target, event))
        if original != source.read_bytes() or original != (out/(target+".bin")).read_bytes():
            raise ValueError("unexpected save write")
        traces.append(lines)
    if traces[0] != traces[1]:
        raise ValueError("different sleep traces")
    print("day two, map, chapter 3/2 OK")


if __name__ == "__main__":
    rom = Path(sys.argv[1]).resolve()
    audit(rom)
    if len(sys.argv) > 2:
        sleep(rom, Path(sys.argv[2]), Path(sys.argv[3]).resolve())
