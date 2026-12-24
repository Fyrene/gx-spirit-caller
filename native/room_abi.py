"""Compile the complete room unit without crossing C object boundaries."""
from pathlib import Path
from overlay_data import overlay
from prepare import read_file,unpack,word,pixel
import sys,hashlib

rom=Path(sys.argv[1]).read_bytes()
if hashlib.sha1(rom).hexdigest()!=Path('../gx-spirit-caller_eur.sha1').read_text().split()[0]:
    raise ValueError('EUR dump mismatch')
src=Path('../src/overlay012/ov012_room.c').read_text()
before='*(OutlineAnimations *)((char *)gOv012_ButtonAnimations + 0x24)'
index='(nextObjects.next - 1)[room->object]'
if src.count(before)!=1 or src.count(index)!=4: raise ValueError('room source changed')
src=src.replace(before,'gOv012_ButtonSizes.outlines').replace(index,'nextObjects.next[room->object-1]')
src+='\n_Static_assert(__builtin_offsetof(ButtonSizes,outlines)==0x021cc06c+0x24-0x021cc080,"EUR outlines");\n'
dest=Path('build/room-abi')
dest.mkdir(exist_ok=True)
(dest/'ov012_room.c').write_text(src)
base,data=overlay(rom,12)
def field(address,size):
    pos=address-base
    if not 0<=pos<=len(data)-size: raise ValueError(address)
    return data[pos:pos+size]
bg=unpack(read_file(rom,'MyRoom/RoomAtari.LZ5bg'))
start=16+word(bg,20)
if bg[start:start+4]!=b'BGDT' or word(bg,start+12)!=1536: raise ValueError('unexpected room map')
offset=start+28+1536
tiles=memoryview(bg)[offset:offset+24576]
expected=bytes(pixel(tiles[32*(32*(y//8)+x//8):],x%8,y%8,4)
               for y in range(192) for x in range(256))
if set(expected)!=set(range(7)): raise ValueError(set(expected))
(dest/'input.bin').write_bytes(field(0x21cc108,24)+field(0x21cc090,6)+expected+bg)
from overlay_paths import OverlayPaths
with (dest/'paths.c').open('w') as f:
    OverlayPaths(rom,12).emit_room(f)

from prepare import layer
import struct
with (dest/'layers.bin').open('wb') as f:
    for name in ['b_bg16_u_'+v for v in 'abc']+['High_'+n for n in ('Door','Disk','Chest','Bed','Pda','Pc')]:
        path='MyRoom/'+name+'.LZ5bg'
        raw=unpack(read_file(rom,path))
        screen=[65535]*(256*192)
        layer(screen,raw)
        f.write(struct.pack('<48sI',path.encode(),len(raw)))
        f.write(raw)
        f.write(struct.pack('<49152H',*screen))
