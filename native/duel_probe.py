"""Prepare scalar EUR data for native duel tests, without ARM code."""
import hashlib
import struct
import sys
from pathlib import Path
from overlay_data import backwards
from prepare import word
import duel_data

rom=Path(sys.argv[1]).read_bytes()
if hashlib.sha1(rom).hexdigest()!=Path('../gx-spirit-caller_eur.sha1').read_text().split()[0]:
    raise SystemExit('Wrong EUR dump')
start,_,base,size=struct.unpack_from('<4I',rom,32)
compressed=rom[start:start+size]
image=backwards(compressed,size+word(compressed,size-4))
with Path('build/duel-fx.bin').open('wb') as out:
    for address,length in [(0x020bef80,16384),(0x020be73c,24),(0x020be724,8)]:
        out.write(image[address-base:address-base+length])
duel_data.generate()
duel_data.pack(rom)

from prepare import read_file
properties=read_file(rom,'bin/CARD_Prop.bin')
indices=read_file(rom,'bin/CARD_IntID.bin')
if len(properties)!=1460*8 or len(indices)!=3040*2 or set(struct.unpack('<3040H',indices))!=set(range(1460)):
    raise ValueError('EUR card table dimensions or ranges')
Path('build/card-lookup.bin').write_bytes(properties+indices)
# CardData_Load's two private DLG tables. Only validated offsets go to the probe.
indices=read_file(rom,'bin/DLG_Indx_F.bin')
text=read_file(rom,'bin/DLG_Text_F.bin')
if len(text)!=24464 or any(x>=len(text) or text.find(b'\0',x)<0 for x in struct.unpack('<596I',indices)):
    raise ValueError('French DLG bounds')
Path('build/card-dialog.bin').write_bytes(indices+text)

path=image[0x020c6a60-base:].split(b'\0',1)[0].decode('ascii')
if path!='bin/CARD_Genre.bin': raise ValueError(path)
genres=read_file(rom,path)
if len(genres)!=1460*8: raise ValueError('EUR genre table bounds')
Path('build/card-genre.bin').write_bytes(genres)

from duel_card_tables import generate
generate(image,base,rom,read_file)
import duel_decks
duel_decks.generate(rom,image,base)
import duel_main_storage
duel_main_storage.generate(image,base)
import duel_scene
duel_scene.generate(image,base)
import duel_readers
duel_readers.generate(image,base,rom,read_file)
