"""Bind verified room and encounter registrations in the private comparison."""
from pathlib import Path
root=Path(__file__).resolve().parent.parent
symbols=(root/'config/eur/arm9/overlays/ov012/symbols.txt').read_text()
if 'Ov012_RunRoomScene kind:function(arm,size=0x50) addr:0x021cc01c' not in symbols:
    raise ValueError('room scene address')
src=Path('build/dispatch.inc').read_text()
old='{"func_ov012_021cc01c",12,1,NULL}'
if src.count(old)!=1: raise ValueError('room bank pair')
entry='{"func_0201261c",-1,-1,NULL}'
main=(root/'config/eur/arm9/symbols.txt').read_text()
if 'Duel_RunScene kind:function(arm,size=0x6ac) addr:0x0201261c' not in main or src.count(entry)!=1:
    raise ValueError('duel scene address')
src=src.replace(entry,'{"Duel_RunScene",-1,-1,duel_dispatch}')
# The replay subset omits room exit. Restore the complete case only
# when the current Scene_Run and archived Scene_Run agree on its call.
case='case 6: func_0200127c(); break;'
current=(root/'src/main/Scene_Run.c').read_text()
previous=Path('../src/main/func_02001540.c').read_text()
if current.count('case 6: Scene_LeaveMapOrRoom(); break;')!=1 or previous.count(case)!=1:
    raise ValueError('review room exit')
anchor='            case 4:'
if src.count(anchor)!=1: raise ValueError('scene switch')
src=src.replace(anchor,'            '+case+'\n'+anchor)
Path('build/variant/room_dispatch.inc').write_text(src.replace(old,'{"Ov012_RunRoomScene",12,1,Ov012_RunRoomScene}'))
