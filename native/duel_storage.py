"""Translate only proven zero-initialised ranges from the EUR assembly manifest."""
from pathlib import Path
import re

src=Path('../src/overlay002')
symbols=Path('../config/eur/arm9/overlays/ov002/symbols.txt').read_text()
addresses={n:int(a,16) for n,a in re.findall(r'^(\w+) kind:bss addr:(0x\w+)',symbols,re.M)}
raw=(src/'bss/data_ov002_bss.s').read_text()
init=(src/'func_ov002_021ae7b8.c').read_text()
ranges={name:int(size,16) for name,size in re.findall(
    r'func_ov002_0229cd5c\(&?(\w+)(?:\.players\[0\])?, (0x\w+)\);',init)}
# A in the original reset routine, through the last word f228.
if 'data_ov002_022cd73c.f228 = 0;' not in init: raise ValueError('reset layout')
ranges['data_ov002_022cd73c']=0x22c
if len(ranges)!=10: raise ValueError(ranges)
start=cursor=addresses['data_ov002_022cd300']
end=addresses['data_ov002_022d0f2c']
for name in sorted(ranges,key=addresses.get):
    if addresses[name]!=cursor: raise ValueError(name)
    cursor+=ranges[name]
if cursor!=end: raise ValueError(cursor)
cursor=start
rows=[]
for name,size in re.findall(r'^\s*\.global (\w+)\n\1:\n\s*\.space (0x\w+)',raw,re.M):
    if cursor==end: break
    if addresses[name]!=cursor: raise ValueError(name)
    rows.append((name,int(size,16)))
    cursor+=int(size,16)
if cursor!=end or {n for n,a in addresses.items() if start<=a<end} != {n for n,_ in rows}:
    raise ValueError('incomplete BSS manifest')
# Two independent zero-initialized ranges. The C++ Menu between them
# requires a real constructor and is intentionally not defined here.
for fragment,begin,stop in (
    (raw,end,addresses['data_ov002_022d11bc']),
    ((src/'bss/data_ov002_bss_2.s').read_text(),addresses['data_ov002_022d1400'],0x022d2980)):
    cursor=begin
    seen=set()
    for name,size in re.findall(r'^\s*\.global (\w+)\n\1:\n\s*\.space (0x\w+)',fragment,re.M):
        if addresses[name]<begin: continue
        if addresses[name]!=cursor or name in seen: raise ValueError(name)
        seen.add(name)
        cursor+=int(size,16)
        rows.append((name,int(size,16)))
    if cursor!=stop or seen!={n for n,a in addresses.items() if begin<=a<stop}:
        raise ValueError('incomplete display storage')
with Path('build/duel_storage.S').open('w') as f:
    print('.bss\n.balign 16',file=f)
    for name,size in rows:
        if name=="data_ov002_022d1b64":
            if size!=12: raise ValueError("card focus layout")
            continue  # pc/card_focus.c owns the native script pointer
        if name=='data_ov002_022d28fc':
            if size!=132:raise ValueError('effect slots')
            print('.balign 16',file=f)
            size=264
        if name=='data_ov002_022d1b7c':
            if size!=0xd74: raise ValueError('display owner')
            print('.balign 16',file=f)
            size=0xd88  # two script slots, two effect slots and alignment
        if name=='data_ov002_022d1400': print('.balign 16',file=f)
        print(f'.globl {name}\n{name}:\n.zero {size}',file=f)
    print('#ifndef _WIN32\n.section .note.GNU-stack,"",@progbits\n#endif',file=f)
print('EUR BSS',len(rows),'labels',sum(size for _,size in rows),'bytes')
