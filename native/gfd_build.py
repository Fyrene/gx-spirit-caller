"""Preserve native callback widths and the 5 contiguous EUR texture records."""
from pathlib import Path
import hashlib,re,struct,sys
from overlay_data import backwards
from prepare import word
rom=Path(sys.argv[1]).read_bytes()
if hashlib.sha1(rom).hexdigest()!=Path('../gx-spirit-caller_eur.sha1').read_text().split()[0]:
    raise ValueError('EUR dump mismatch')
start,_,base,size=struct.unpack_from('<4I',rom,32)
data=rom[start:start+size]
arm9=backwards(data,size+word(data,size-4))
rels=(Path('../config/eur/arm9')/'relocs.txt').read_text()
lines=['#include "gfd.h"','Slot data_02102120[5]={']
for i in range(5):
    row=struct.unpack_from('<iiiihhI',arm9,0x2102120-base+24*i)
    if row[:3]!=(-1,-1,0) or row[4]!=i or row[5]!=-1: raise ValueError(row)
    lines.append('{'+','.join(map(str,row))+'},')
lines.append('};')
for name,num in [('data_02102104',2),('data_0210210c',5)]:
    entries=[]
    for i in range(num):
        ptr=int(name[5:],16)+4*i
        address=word(arm9,ptr-base)
        if f'from:0x{ptr:08x} kind:load to:0x{address:08x} module:main' not in rels:
            raise ValueError(name)
        j,rem=divmod(address-0x2102120,24)
        if rem or j not in range(5): raise ValueError(j)
        entries.append('data_02102120+'+str(j))
    lines.append('Slot *'+name+'['+str(num)+']={'+','.join(entries)+'};')
lines.extend(['unsigned short data_021a08e0;', 'Heap data_021a08e4;',
              'TextureAlloc data_021020f4;', 'PaletteAlloc data_021020fc;',
              'FrameFree data_021020f8,data_02102100;'])
# All nine full definitions, with the same declarations for mutable shared
# members. The original separate units disagree on callback return types.
src=Path('../src/main')
for stem in ['NNS_GfdAllocFrmTexVram','NNS_GfdAllocFrmPlttVram','NNS_GfdFreeFrmTexVram',
             'NNS_GfdFreeFrmPlttVram','NNSi_GfdSetTexNrmSearchArray','NNS_GfdResetFrmPlttVramState',
             'NNS_GfdResetFrmTexVramState','NNS_GfdInitFrmPlttVramManager','NNS_GfdInitFrmTexVramManager']:
    path,=src.glob(stem+'*.c')
    text=path.read_text()
    match=re.search(r'^(?:static inline int front|(?:u32|int|void) '+stem+r')\(',text,re.M)
    if not match: raise ValueError(path)
    body=text[match.start():]
    body=body.replace('&data_02102120+', 'data_02102120+').replace('&data_02102138','&data_02102120[1]').replace('&data_02102150','&data_02102120[2]')
    for old,new in [('f0','start'),('f4','end'),('f8','enabled'),('fc','halfSize')]:
        body=body.replace('s->'+old,'s->'+new)
    body=body.replace('(void *)NNS_Gfd','NNS_Gfd')
    lines.append(body)
Path('build/gfd.c').write_text('\n'.join(lines)+'\n')
