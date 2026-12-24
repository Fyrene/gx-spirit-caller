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
