"""Interior scene views and ownership of decompressed room resources."""
from pathlib import Path
import struct,sys
from review_ai_choice import compare_batch
sys.path.insert(0,str(Path(__file__).resolve().parents[1]))
from overlay_data import overlay

base,data=overlay(Path(sys.argv[1]).read_bytes(),12)
paths=struct.unpack_from('<6I',data,0x21cc0d8-base)
actual=[data[p-base:p-base+40].split(b'\0')[0].decode() for p in paths]
assert actual==['/MyRoom/RoomAtari.LZ5bg']+['map/Nisi_Atari.LZ5bg']*5
tables=Path('pc/room_paths.c').read_text()
assert 'static const char hit[] = "'+actual[1]+'";' in tables
assert 'RoomPaths gOv012_HitMapPaths = {{"'+actual[0]+'", hit, hit, hit, hit, hit}};' in tables
def project(key,s):
    def edit(x,y):
        nonlocal s
        assert s.count(x)==1,(x,s.count(x))
        s=s.replace(x,y)
    assert s.startswith('{')
    if key=='Ov011_InitMap':
        edit('NNS_FndInitAllocatorForExpHeap(&gOv011_Allocator, data_02104f1c.heap, 4);',
             'scene_init_allocator(&gOv011_Allocator,PC_SCENE_HEAP,4);')
        s='{\n    if (!pc_map_tables_load()) abort();\n'+s[1:]
    if key=='Ov012_LoadHitMap':
        edit('case VIEW_MAP:', '''case VIEW_MAP:
        if ((unsigned)room->object >= sizeof files.paths / sizeof files.paths[0]) abort();''')
        edit('break;\n    }\n    room->hitMap =','break;\n    default: abort();\n    }\n    room->hitMap =')
    if key=='Ov012_FreeRoom':
        edit('VBlank_ClearCallback();','VBlank_ClearCallback();\n    pc_release_story_script();')
        edit('gOv012_Room.unk190','&gOv012_Room.unusedOwner')
        edit('GameText_Free();','Ov000_FreeWindow();\n    GameText_Free();\n    Text_FreeFonts();')
        s='{\n#include <stddef.h>\n_Static_assert(offsetof(PathOwner,path)==0x50,"path");\n'+s[1:]
    return s
neg={'Ov011_InitMap':('FX(25)','FX(26)'),
     'Ov012_LoadHitMap':('files.paths[0];','files.paths[1];'),
     'Ov012_FreeRoom':('Ov000_FreeWindow();','Ov000_FreeBlockList();')}
compare_batch(Path(sys.argv[2]),'scene-owners',neg.keys(),project,neg)
