"""Check the transfer sites, EUR keyboard pages and isolated backup records."""
from pathlib import Path
import re
import struct
import sys
sys.path.insert(0,str(Path(__file__).resolve().parents[1]))
from prepare import read_file
from overlay_data import overlay

rom=Path(sys.argv[1]).read_bytes()
base,data=overlay(rom,6)
original=Path('../src/overlay006/ov006_deck_edit.c').read_text()
native=Path('pc/deck/ov006_deck_edit.c').read_text()
for which,owner,call,ptr in [
    ('OpenDeck','deck',0x021b2a14,0x021b2a44),
    ('CloseDeck','deck',0x021b2a9c,0x021b2af4),
    ('OpenRecipe','recipe',0x021b2b90,0x021b2bc0),
    ('CloseRecipe','recipe',0x021b2c1c,0x021b2c88)]:
    assert struct.unpack_from('<I',data,call-base)[0]==0xeb000000 | (((0x020a978c-call-8)//4)&0xffffff)
    assert struct.unpack_from('<I',data,ptr-base)[0]==0x021cf158
    signature='int Ov006_'+which+'NameEntry(void) {'
    def body(unit):
        assert unit.count(signature)==1
        return unit.split(signature)[1].split('\n}')[0]
    dst,src='gOv006_TypedName',owner+'->name'
    if which.startswith('Close'):
        dst,src=src,dst
    old=f'sprintf({dst}, {src});'
    new=f'copy_name({dst}, sizeof {dst}, {src}, sizeof {src});'
    assert body(original).count(old)==1
    assert body(original).replace(old,new)==body(native),which
for lang in 'EGFIS':
    idx,txt=(read_file(rom,'bin/GAME_'+key+'_'+lang+'.bin',ignore_case=True) for key in ('Indx','Text'))
    start,end=struct.unpack_from('<II',idx,0xf9*4)
    assert txt[start:end].split(b'\0')[0].index(b'%')==6
left,right=[Path(name).read_bytes() for name in sys.argv[2:4]]
assert left==right and len(left)==0x40000
assert struct.unpack_from('<I',left,0x10000)[0]==0x59475243
record=left[0x10008:0x1012c]
assert record[:26]==bytes([3])+b'B'*24+b'\0' and record[27]==0xa5
assert struct.unpack_from('<3I',record,28)==(40,2,3)
assert struct.unpack_from('<H',record,40+78)[0]==4507
assert struct.unpack_from('<H',record,290)[0]==0x1234
assert left[0x10200:0x10400]==b'\xff'*512
print('4 EUR name sites, 5 symbol pages and identical 256 KiB test backups')
