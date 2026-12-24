"""Bind only the verified overlay 12 registration in the private comparison."""
from pathlib import Path
root=Path(__file__).resolve().parent.parent
symbols=(root/'config/eur/arm9/overlays/ov012/symbols.txt').read_text()
if 'Ov012_RunRoomScene kind:function(arm,size=0x50) addr:0x021cc01c' not in symbols:
    raise ValueError('room scene address')
src=Path('build/dispatch.inc').read_text()
old='{"func_ov012_021cc01c",12,1,NULL}'
if src.count(old)!=1: raise ValueError('room bank pair')
Path('build/variant/room_dispatch.inc').write_text(src.replace(old,'{"Ov012_RunRoomScene",12,1,Ov012_RunRoomScene}'))
