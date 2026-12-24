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
with Path('build/duel_storage.S').open('w') as f:
    print('.bss\n.balign 16',file=f)
    for name,size in rows:
        print(f'.globl {name}\n{name}:\n.zero {size}',file=f)
    print('#ifndef _WIN32\n.section .note.GNU-stack,"",@progbits\n#endif',file=f)
print('EUR BSS',len(rows),'labels',end-start,'bytes')
