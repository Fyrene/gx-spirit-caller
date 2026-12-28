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

for addr,root in [(0x21c2504,0x20fb5c0),(0x21c2508,0x20fb980),(0x21c250c,0x20fc160),
                  (0x21cbbc8,0x21cbbd8)]:
    assert struct.unpack_from('<I',data,addr-base)[0]==root
digits=data[0x21cbbd8-base:0x21cbbd8-base+22]
assert digits==b''.join(bytes([0x82,0x4f+i]) for i in range(10))+bytes([0x81,0x7c])
relocs=Path('../config/eur/arm9/overlays/ov006/relocs.txt').read_text()
calls=re.findall(r'from:0x(\w+) kind:arm_call to:0x021c3c78 ',relocs)
assert calls==['021c2484','021c2f10']
for pc in map(lambda x:int(x,16),calls):
    load,branch=struct.unpack_from('<II',data,pc-base-4)
    assert load==0xe3a01001 and branch==0xeb000000 | (((0x21c3c78-pc-8)//4)&0xffffff)
print("3 recipe script roots, 11 digit glyphs and both load=1 callers")

# The only two changes guard an unassigned menu. Keep the whole dispatch pinned.
source=Path('../src/overlay006/Ov006_OpenListMenu.c').read_text()
native=Path('pc/deck/Ov006_OpenListMenu.c').read_text()
assert source.replace('int menu;', 'int menu = -1;').replace(
    '    Ov006_SetPopupWindowTiles','    if (menu < 0) return 0;\n    Ov006_SetPopupWindowTiles')==native
assert set(re.findall(r'case LIST_(\w+):',source))=={'TRUNK','SIDE','DECK','FUSION','RELATED'}
assert 'menu = -1;\n                found = 0;' in source
assert 'if (!found) {\n            return 0;' in source
print("11 EUR popup records, five list cases and unassigned menu guard")
