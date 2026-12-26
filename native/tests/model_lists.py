"""Independent EUR static YIMD list stream for tests/resource_eur.c.
Use the game archive order, the default camera with no material overrides
and no animation. This is a command check, not a visual oracle."""
from pathlib import Path
import hashlib
import struct
import sys
import zlib

sys.path.insert(0, str(Path(__file__).resolve().parents[1]))
from prepare import read_file, unpack, word
from overlay_data import backwards


def chunks(data, lengths):
    # Large models load matrices on the CPU at every MTX_RESTORE.
    begin = at = 0
    while at < len(data):
        command = word(data, at)
        end = at + 4 + lengths[command] * 4
        if end > len(data):
            raise ValueError("incomplete geometry command")
        if command == 0x14:
            if at > begin:
                yield data[begin:at]
            begin = end
        at = end
    if begin < at:
        yield data[begin:at]


def submissions(model, lengths):
    materials = word(model, 36)
    lists, nodes, slots, pairs = (word(model, i) for i in (44, 52, 56, 68))
    pending = [0]
    while pending:
        node = nodes + 104 * pending.pop()
        first, second, visible, count, start = struct.unpack_from('<bbbhh', model, node+65)
        pending.extend(i for i in (second, first) if i != -1)
        if not visible:
            continue
        for i in range(count):
            material, index = struct.unpack_from('<II', model, pairs + 4*start + 8*i)
            if not (model[materials+70] or model[materials+88*material+69]):
                continue
            addr, size = struct.unpack_from('<II', model, lists + 8*index)
            data = model[addr:addr+size]
            if slots > 31:
                yield from chunks(data, lengths)
            else:
                yield data


rom = Path(sys.argv[1]).read_bytes()
if hashlib.sha1(rom).hexdigest() != Path('../gx-spirit-caller_eur.sha1').read_text().split()[0]:
    raise SystemExit('Expected EUR dump')
start, _, base, size = struct.unpack_from('<4I', rom, 32)
image = backwards(rom[start:start+size], size+word(rom, start+size-4))
lengths = image[0x020b4908-base:0x020b4a08-base]
if word(image, 0x020b4a08-base) != 12:
    raise ValueError("material fraction bits")
calls = total = crc = 0
for name in read_file(rom, 'effect', True):
    archive = unpack(read_file(rom, 'effect/'+name))
    at = 16
    sections = {}
    for _ in range(3):
        tag, size = struct.unpack_from('<4sI', archive, at)
        sections[tag] = archive[at+8:at+size]
        at += size
    fat = sections[b'BTAF']
    for i in range(word(fat, 0)):
        lo, hi = struct.unpack_from('<II', fat, 4 + i*8)
        model = sections[b'GMIF'][lo:hi]
        if model.startswith(b'YIMD'):
            for chunk in submissions(model, lengths):
                calls += 1
                total += len(chunk)
                crc = zlib.crc32(chunk, crc)
print(f"EUR static submissions {calls} bytes {total} CRC {crc:08x}")
if (calls, total, crc) != (2548, 3733188, 0x32f73fea):
    raise SystemExit("unexpected EUR geometry stream")
