"""Read all six hit map pointers from overlay 11, keeping data private."""
import hashlib
import struct
import sys
from pathlib import Path
from overlay_data import overlay
from prepare import read_file, unpack, word

rom = Path(sys.argv[1]).read_bytes()
if hashlib.sha1(rom).hexdigest() != Path('../gx-spirit-caller_eur.sha1').read_text().split()[0]:
    raise SystemExit('Wrong EUR dump')
base, data = overlay(rom, 11)
files = {'map/'+n.lower():'Map/'+n for n in read_file(rom, 'Map', True)}
with Path('build/hit.bin').open('wb') as out:
    for i in range(6):
        address = word(data, 0x021d38e8 - base + 4*i)
        key = data[address-base:].split(b'\0', 1)[0].decode('ascii').lstrip('/').lower()
        path = files[key]
        raw = unpack(read_file(rom, path))
        offset = raw.index(b'BGDT')
        size = raw[offset+10]
        count = 4096 if i else 1024
        if size not in (2,4) or word(raw,offset+12) != count*size or len(path)>=48:
            raise ValueError(path)
        out.write(struct.pack('<48sI', path.encode(), len(raw)))
        out.write(raw)
        # Independent row-major decode of the 8x8 tiles. The island caller
        # consumes only the low nibble returned by the original accessor.
        width = 512 if i else 256
        tiles = memoryview(raw)[offset+28+size*count:]
        digest = 2166136261
        for y in range(width):
            for bx in range(width//8):
                entry = offset+28+size*((y//8)*(width//8)+bx)
                tile = struct.unpack_from('<H',raw,entry)[0] & 1023
                start = (tile*8 + y%8)*(8 if i else 4)
                for x in range(8):
                    colour = tiles[start+x] if i else (tiles[start+x//2] >> (4*(x%2))) & 15
                    digest = ((digest ^ colour)*16777619) & 0xffffffff
        out.write(struct.pack('<I', digest))
