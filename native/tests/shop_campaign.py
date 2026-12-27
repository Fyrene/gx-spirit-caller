"""Exercise the EUR shop using only title-run controller input and disposable saves."""
import os
from pathlib import Path
import struct
import sys
import zlib
from opening_campaign import CASES, play

sys.path.insert(0, str(Path(__file__).resolve().parents[1]))
from prepare import unpack


def route(buy):
    keys = dict(CASES["skip"][1])
    keys.update({510:16, 526:16, 542:1, 616:128, 645:1})
    keys.update({t:1 for t in range(740, 5753, 90)})
    keys.update({5810:1, 5840:1})  # First pack, first copy.
    if not buy:
        keys.update({5870:1, 5920:2, 6000:2, 6200:2, 6420:2})
        keys.update({t:2 for t in range(6510, 6961, 90)})
        return keys
    keys.update({5870:1024, 5920:1, 6500:2, 6570:2})  # Pay, open, finish, leave.
    keys[6660] = 2
    keys.update({t:2 for t in range(6760, 7301, 90)})
    # Re-enter the store, return to the Academy, leave and select the dorm.
    keys.update({7570:1, 7670:1, 7790:2, 8020:128, 8060:128, 8100:128,
                 8140:1, 8250:2, 8480:1, 8640:2, 8770:2, 8900:1, 8920:128,
                 8940:128, 8960:1, 9210:16, 9226:16, 9242:1, 9334:1, 9410:1,
                 9490:1, 9550:1, 9620:1, 9710:1})
    return keys


def inventory(lines, tick):
    row, = [s.split() for s in lines if s.startswith(f"inventory {tick} ")]
    return tuple(map(int, row[2:6])), bytes.fromhex(row[6])


def second_generation(source, bought):
    return saved_generation(source, bought, 2)


def saved_generation(source, bought, generation):
    if generation < 2:
        raise ValueError("expected an existing campaign")
    start = 0x20000 + ((generation - 1) % 4) * 0x8000
    if (bought[0x20000:start] != source[0x20000:start] or
            bought[start+0x8000:] != source[start+0x8000:]):
        raise ValueError("other save slots changed")
    return read_generation(bought, generation)


def read_generation(bought, generation):
    if generation < 1 or len(bought) != 262144:
        raise ValueError("invalid device or generation")
    start = 0x20000 + ((generation - 1) % 4) * 0x8000
    blocks = []
    for offset in (start, start+0x4000):
        tag, seq, size, crc = struct.unpack_from("<4I", bought, offset)
        if (tag, seq) != (0x59474454, 1000000000+generation) or not 4 <= size <= 6924:
            raise ValueError("wrong save generation")
        block = bought[offset+16:offset+16+size]
        if len(block) != size or zlib.crc32(block) != crc:
            raise ValueError("corrupt save")
        blocks.append(block)
    if blocks[0] != blocks[1]:
        raise ValueError("save copies differ")
    image = block if size == 6924 else unpack(block)
    if len(image) != 6924:
        raise ValueError("wrong save size")
    return image


def verify(source, bought, cancelled, purchase, cancel, reload):
    before, old = inventory(purchase, 5800)
    after, new = inventory(purchase, 10499)
    if before != (513, 50, 0, 0) or after != (363, 49, 150, 0):
        raise ValueError((before, after))
    if cancelled != source or inventory(cancel, 7449) != (before, old):
        raise ValueError("cancel changed inventory or backup")
    for event in ("shop 5850 step 4 price 150", "shop 5880 step 4 price 0",
                  "transition 6020 frame 6027 mode 8"):
        if not any(line.startswith(event+" ") for line in cancel):
            raise ValueError(event)
    deltas = [(y >> shift & 15) - (x >> shift & 15)
              for x, y in zip(old, new, strict=True) for shift in (0, 4)]
    if len(deltas) != 1460 or sorted(d for d in deltas if d) != [1]*5:
        raise ValueError("expected five different cards")
    image = second_generation(source, bought)
    if image[0xc74:0xc74+730] != new or image[0x156d] != 49:
        raise ValueError("saved collection or stock differs")
    if inventory(reload, 1199) != (after, new) or not any(
            s.startswith("transition 586 frame 593 mode 4 ") for s in reload):
        raise ValueError("failed return to map with purchased cards")


def run(rom, out, source):
    os.environ["GX_TEST_INVENTORY"] = "1"
    original = source.read_bytes()
    out.mkdir()
    traces = {}
    for target in ("host", "win"):
        for name, keys, count in (("buy", route(True), 10500), ("cancel", route(False), 7450)):
            folder = out / (target+"-"+name)
            folder.mkdir()
            play(rom, folder, target, keys, count, source)
            traces[target, name] = (folder/(target+".log")).read_text().splitlines()
    for name in ("buy", "cancel"):
        if traces["host", name] != traces["win", name]:
            raise ValueError("Linux/Wine divergence in "+name)
    for target, other in (("host", "win"), ("win", "host")):
        device = (out/(target+"-buy")/(target+".bin")).resolve()
        before = device.read_bytes()
        folder = out / ("reload-"+other)
        folder.mkdir()
        keys = dict(CASES["skip"][1])
        keys.update({510:16, 540:1})
        play(rom, folder, other, keys, 1200, device)
        if source.read_bytes() != original or before != device.read_bytes() or (
                folder/(other+".bin")).read_bytes() != before:
            raise ValueError("source changed during replay")
        verify(original, before, (out/(target+"-cancel")/(target+".bin")).read_bytes(),
               traces[target, "buy"], traces[target, "cancel"],
               (folder/(other+".log")).read_text().splitlines())
    print("Purchase, cancellation, duplicate saves and cross-loads passed")


if __name__ == "__main__":
    run(Path(sys.argv[1]).resolve(), Path(sys.argv[2]), Path(sys.argv[3]).resolve())
