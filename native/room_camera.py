"""Typed views of the replay's sine table for the complete camera units."""
from pathlib import Path

symbols=Path('../config/eur/arm9/symbols.txt').read_text().splitlines()
for name,address in [('gSinCosTable',0x020bef80),('data_020bf280',0x020bf280)]:
    if f'{name} kind:data(any) addr:0x{address:08x}' not in symbols:
        raise ValueError(name)
source=Path('../src/overlay000/Ov000_InitCamera.c').read_text()
decl='extern const short data_020bf280[][2];'
if source.count(decl)!=1: raise ValueError(decl)
Path('build/room_camera.inc').write_text(source.replace(decl,'#define data_020bf280 (data_020bef80 + 192)'))
