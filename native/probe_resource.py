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

# The route labels overlap other named arrays in the EUR image. Read each
# by its own address and size instead of computing a stride from labels.
with Path('build/routes.bin').open('wb') as out:
    for address, size in ((0x021d3034,20),(0x021d323c,125),(0x021d32ba,144)):
        out.write(data[address-base:address-base+size])
    for i in range(4):
        address = word(data,0x021d2fd4-base+i*4)
        path = data[address-base:].split(b'\0',1)[0]
        if len(path)>=48:
            raise ValueError(path)
        out.write(struct.pack('<48s',path))
    start, shared = overlay(rom,0)
    out.write(shared[0x021b63bc-start:0x021b63bc-start+64])

Path('build/people.nanr').write_bytes(unpack(read_file(rom,'Map/HitoObj.LZnanr')))
with Path('build/area_paths.bin').open('wb') as out:
    for i in range(5):
        address=word(data,0x021d38a8-base+i*4)
        name=data[address-base:].split(b'\0',1)[0]
        if len(name)>=48 or not name.lower().startswith(b'map/sima_'):
            raise ValueError(name)
        out.write(struct.pack('<48s',name))
# The first EUR record follows the route section table. The preceding
# apparent "area zero" is other data, not a place record.
base, data = overlay(rom, 11)
areas = data[0x021d334a-base:0x021d334a-base+5*0x72]
if len(areas)!=570 or any(count>8 for count in areas[::0x72]):
    raise ValueError('invalid area records')
Path('build/areas.bin').write_bytes(areas)
# Only the picture indices, excluding the following camera vectors and ARM pointers.
Path('build/pictures.bin').write_bytes(data[0x021d3060-base:0x021d3090-base] +
                                       data[0x021d3188-base:0x021d31d8-base] +
                                       data[0x021d3020-base:0x021d3034-base] +
                                       data[0x021d3583-base:0x021d3589-base] +
                                       data[0x021d358b-base:0x021d3591-base])

# The entries of the walk grid are 16-pixel cells. The map itself is a
# 32x32 tile index array, independent of the 512x512 radar hit colours.
with Path('build/hit.bin').open('ab') as out:
    for i in range(1,6):
        addr=word(data,0x021d3900-base+i*4)
        path=files[data[addr-base:].split(b'\0',1)[0].decode('ascii').lstrip('/').lower()]
        raw=unpack(read_file(rom,path))
        pos=raw.index(b'BGDT')
        if word(raw,pos+12)!=2048 or len(path)>=48: raise ValueError(path)
        digest=2166136261
        for entry in struct.unpack_from('<1024H',raw,pos+28):
            colour=entry&1023
            if colour>=32: raise ValueError(path)
            digest=((digest^colour)*16777619)&0xffffffff
        out.write(struct.pack('<48sI',path.encode(),len(raw)))
        out.write(raw)
        out.write(struct.pack('<I',digest))

# Three scalar main tables. Stop before each neighbouring object and do
# not import pointers or executable instructions.
from overlay_data import backwards
start,_,base,size=struct.unpack_from('<4I',rom,32)
compressed=rom[start:start+size]
image=backwards(compressed,size+word(compressed,size-4))
with Path('build/placement.bin').open('wb') as out:
    for address,length in [(0x020b6ec4,8*96*2*20),(0x020b59ec,6*12),(0x020c59ec,4)]:
        block=image[address-base:address-base+length]
        if len(block)!=length: raise ValueError(address)
        out.write(block)

# Same one-based index as SPOT_PATH in ov011_core.h. Resolve each EUR
# pointer separately and leave unused slots empty.
base,data=overlay(rom,11)
with Path('build/spot_paths.bin').open('wb') as out:
    for i in range(1,6):
        for j in range(10):
            ptr=word(data,0x021d38f0-base+40*i+4*j)
            if not ptr:
                out.write(bytes(48))
                continue
            if not base<=ptr<base+len(data): raise ValueError((i,j,ptr))
            name=data[ptr-base:].split(b'\0',1)[0].decode()
            path=files[name.lower()].encode() if name else b''
            if len(path)>=48: raise ValueError(name)
            out.write(struct.pack('<48s',path))
