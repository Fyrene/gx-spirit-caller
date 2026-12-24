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
# The replay owns the native cell object. Do not dereference its DS layout.
call='SpriteList_AddCell(ENGINE_MAIN, sprite->cell,'
if src.count(call)!=1: raise ValueError('room cell access')
src=src.replace(call,'map_add_animation(ENGINE_MAIN, sprite,')
(dest/'ov012_room.c').write_text('extern void *map_add_animation(int,void *,int *,int,int,void *,int,int,int,int,int,int);\n'+src)
button=Path('../src/overlay000/Ov000_AddButtonSprite.c').read_text()
if button.count(call)!=1: raise ValueError('button cell access')
(dest/'back.inc').write_text(button.replace(call,'map_add_animation(ENGINE_MAIN, sprite,'))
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

# The EUR person bank has four sequences. The DS declaration with three
# pointers would alias mapButtonSprites[0] on creation and release it twice.
header=Path('../include/game/ov012_core.h').read_text()
# The anonymous owner is passed to an original typed cleanup routine.
if header.count("char unk190[0xc8];")!=1: raise ValueError("room path owner")
header=header.replace("char unk190[0xc8];","_Alignas(void *) char unk190[0xc8];")
if header.count('personSprites[3]')!=1: raise ValueError('review room sprite capacity')
for folder,name,count in [('Map','HitoObj',4),('Map','SitaMapButton',8),('MyRoom','Room_Obj',10),
                          *(('Map','Youbi_'+lang,7) for lang in 'efgijs')]:
    bank=unpack(read_file(rom,folder+'/'+name+'.LZnanr'))
    if bank[16:20]!=b'KNBA' or int.from_bytes(bank[24:26],"little")!=count: raise ValueError(name)
(dest/'game').mkdir(exist_ok=True)
(dest/'game/ov012_core.h').write_text(header.replace('"ov000_core.h"','"game/ov000_core.h"').replace('personSprites[3]','personSprites[4]'))
# Test-only roots use the original load and release calls verbatim.
load=src[src.index('    files = gOv012_RoomFiles.sprites;'):src.index('    Ov000_InitScripts();')]
free=src[src.index('    SpriteSet_Free('):src.index('    GameText_Free();')]
if load.count('SpriteSet_Load(')!=4 or free.count('SpriteSet_Free(')!=4: raise ValueError('room banks')
(dest/'banks.inc').write_text('static void check_load(void) { RoomSpriteFiles files; SpriteFiles weekdayFiles;\n'+load+
                              '}\nstatic void check_free(void) {\n'+free+'}\n')
