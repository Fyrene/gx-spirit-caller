"""Private test vectors from EUR overlay 2 descriptors, before any PC rendering."""
import struct
import sys
from pathlib import Path
from overlay_data import backwards, overlay
from prepare import read_file, unpack

rom = Path(sys.argv[1]).read_bytes()
base, ov = overlay(rom, 2)
p, _, main, length = struct.unpack_from('<4I', rom, 32)
code = rom[p:p+length]
arm = backwards(code, length + int.from_bytes(code[-4:], 'little'))
text = arm[0x020b4728-main:0x020b4748-main]


def string(address):
    return ov[address-base:ov.index(0, address-base)].decode('ascii')


def pointer(address):
    return struct.unpack_from('<I', ov, address-base)[0]


def upload(address, tile, palette, extended=False, label=None):
    path = string(address)
    if label is not None:
        path %= string(label)
    assert '%' not in path and len(path) < 32
    raw = unpack(read_file(rom, path.lstrip('/').replace('#', 'E'), ignore_case=True))
    assert raw[:4] == b'NTBG' and raw[16:20] == b'PALT'
    size, count = struct.unpack_from('<II', raw, 20)
    obj = 16 + size
    assert raw[obj:obj+4] == b'OBJD' and 12 + count*2 <= size
    metadata, n = struct.unpack_from('<I12xI', raw, obj+12)
    start = obj + 32 + ((metadata + 3) & ~3)
    assert start + n <= len(raw)
    if tile >= 0:
        assert tile + n <= len(tiles)
        tiles[tile:tile+n] = raw[start:start+n]
    if palette >= 0:
        dest = ext if extended else ordinary
        assert palette + 2*count <= len(dest)
        dest[palette:palette+2*count] = raw[28:28+2*count]


arrow = [(0x022cba18, 0x400, 0x200, True)]
pair = [(0x022cba2c, 0x800, 0x40), (0x022cba40, 0x3600, 0xa0)]
field = [(0x022cc218, 0, 0), (0x022cc230, 0x9480, 0x200, True),
         (0x022cc248, 0xa080, -1, True), (0x022cc264, 0xa480, -1, True),
         (0x022cc280, 0xb280, -1, True), (0x022cc29c, 0x3400, 0x80),
         (0x022cc2b0, 0x8980, 0x1a0), (0x022cc2c8, -1, 0x1c0)] + pair + arrow
buttons = [(0x022cc77c, 0x5880, 0x20), (0x022cc794, 0x3b00, 0xc0)]
for j in range(5):
    buttons.append((0x022cc764, 0x5f80 + j*0x800, -1, False, pointer(0x022ca4d0 + j*4)))
for j in range(2):
    buttons.append((pointer(0x022ca4c8 + j*4), -1, (j+2)*512, True))
cases = [arrow, pair, field, [(0x022cc7b0, 0x1400, 0x200, True)], buttons,
         [(0x022cc32c, 0xb980, -1)], [(0x022cc348, 0xb980, 0x60)],
         [(0x022cc364, 0xc980, -1)], [(0x022cc2e0, 0xae80, -1, True)],
         [(0x022cc2f8, 0xae80, -1, True)]]
with Path(sys.argv[2]).open('wb') as out:
    for case in cases:
        tiles, ordinary, ext = (bytearray([0xa5])*n for n in (0x40000, 512, 8192))
        for args in case:
            upload(*args)
        if case is buttons:
            ordinary[0xe0:0x100] = text
        out.write(tiles + ordinary + ext)
print(len(cases), 'field cases,', sum(map(len, cases)), 'uploads')
