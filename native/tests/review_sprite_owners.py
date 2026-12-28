"""Private EUR bank sizes, adjacent DS records and direct ABI comparisons."""
from pathlib import Path
import re
import struct
import sys
import tempfile
from review_objects import production_flags, build, compare, TARGETS
from review_sprites import banks, nitro, rewrite
sys.path.insert(0,str(Path(__file__).resolve().parents[1]))
from overlay_data import overlay

rom = Path(sys.argv[1]).read_bytes()
banks(rom)
def sequences(blob):
    assert blob[:4]==b'RNAN' and blob[16:20]==b'KNBA'
    return struct.unpack_from('<H',blob,24)[0]

files = {k.lower(): sequences(v) for k,v in nitro(rom,b'nanr')}
portraits = [n for k,n in files.items() if k.startswith(b'bustup/')]
assert len(portraits)==96 and set(portraits)=={18}

base, data = overlay(rom,11)
# Verify each of the 20 pointers in physical order, including the
# separately named fifth row beyond the four-element C array.
symbols = Path('../config/eur/arm9/overlays/ov011/symbols.txt').read_text()
sizes = []
for i,name in enumerate(('TyuouObj1','NisiObj','MinamiObj','HigasiObj','KitaObj')):
    row = struct.unpack_from('<4I',data,0x021d3138-base+16*i)
    for ptr,kind in zip(row,('Ncer','Nanr','Ncgr','Nclr'),strict=True):
        assert f'gOv011_Path{name}{kind} kind:data(any) addr:0x{ptr:08x}\n' in symbols
    a = row[1]-base
    sizes.append(files[bytes(data[a:data.index(0,a)]).lower()])
assert sizes==[4,8,6,6,4]
print('96 portraits x 18, areas',sizes)
base, data = overlay(rom,19)
buttons = [(228,165,26,26,2,0),(164,165,40,24,2,0),(232,8,24,20,1,0),(232,131,24,20,1,0)]
source = Path('../src/overlay019/gOv019_BackButton.c').read_text()
for i,b in enumerate(buttons):
    assert struct.unpack_from('<HHBBHH',data,0x021b5ba0-base+10*i)==b
    assert '{ '+', '.join(map(str,b))+' }' in source
reader = Path('../src/overlay019/Ov019_ReadListInput.c').read_text()
assert 'if (list->button > BUTTON_NONE)' in reader
assert set(re.findall(r'list->button = (.*?);',reader))=={'BUTTON_NONE','BUTTON_GO','2 - (list->button - 1)'}

def convert(text, name):
    def load(m):
        a,b,arr,pic,pal,engine,paths,ext,size,loaded = (x.strip() for x in m[1].split(','))
        assert engine=='ENGINE_MAIN'
        if name=='Ov011_LoadPlaceSprites':
            assert paths=='&gOv011_PlaceFiles[area - 1]' and size=='4 * PALETTE_SIZE'
            paths='files'
        else:
            assert size=='-1' and ext=='1'
            size='0'  # Both defer transfer. The EUR condition is s4 > 0.
        capacity=f'sizeof {arr} / sizeof {arr}[0]'
        return 'pc_load_cell_set('+', '.join([a,b,arr,capacity,pic,pal,engine,paths,ext,size,loaded])+');'
    if name=='Ov019_AddListSprites':
        key='&gOv019_BackButton + (2 - list->button)'
        assert text.count(key)==1 and 'if (list->button > 0)' in text
        return text.replace(key,'list->button == BUTTON_BACK ? &gOv019_BackButton : gOv019_GoButton')+'''
_Static_assert(sizeof(Button)==10 && BUTTON_GO==1 && BUTTON_BACK==2,"adjacent buttons");
'''
    if name=='Ov019_AddPortraitSprites':
        text,tag=rewrite(text,'overlay019')
        assert tag=='sprite-owner' and text.count('pc_submit_cell(')==4
        calls='\n'.join(f'pc_submit_cell(ENGINE_MAIN, info->portrait.sprites[{i}], 0, position, {6-i}, 3, PORTRAIT_PICTURE_OFFSET, EXTENDED_PALETTE_SIZE);' for i in range(3))
        assert calls in text
        return text.replace(calls,'for(int i=0;i<3;++i) pc_submit_cell(ENGINE_MAIN, info->portrait.sprites[i], 0, position, 6-i, 3, PORTRAIT_PICTURE_OFFSET, EXTENDED_PALETTE_SIZE);')
    if name=='Ov011_LoadPlaceSprites':
        text='#include "cell_set.h"\n#include <stdlib.h>\n'+text.replace('SpriteSet_Load(','''
    if(area<1 || area>AREAS) abort();
    const SpriteFiles *files=area==AREA_NORTH?&gOv011_NorthFiles:&gOv011_PlaceFiles[area-1];
    SpriteSet_Load(''')
    if name=='Ov017_LoadSpirit':
        prefix,call=text.split('SpriteSet_Load(')
        text=prefix+'FigureSprites *part=&player->parts[PART_SPIRIT];\n    SpriteSet_Load('+call.replace('player->parts[PART_SPIRIT].','part->',3)
    text,count=re.subn(r'SpriteSet_Load\(([^;]+)\);',load,text)
    assert count==(2 if name=='Ov019_LoadPortraits' else 1)
    return text

flags=production_flags()
for path in ('Ov011_LoadPlaceSprites','closet/Ov017_LoadSpirit','pda/Ov019_LoadPortraits',
             'pda/Ov019_AddListSprites','pda/Ov019_AddPortraitSprites'):
    unit=Path('pc',path+'.c')
    src=Path('../src','overlay'+unit.name[2:5],unit.name)
    candidate=convert(src.read_text(),unit.stem)
    checks=('_Static_assert(AREAS==5 && AREA_NORTH==5 && sizeof(((MapWork *)0)->placeSprites)==8*sizeof(void *),"places");'
            if path.startswith('Ov011') else '_Static_assert(sizeof(((FigureSprites *)0)->sprites)==19*sizeof(void *),"portrait");')
    with tempfile.TemporaryDirectory(dir='build',prefix='review-owners-') as scratch:
        directory=Path(scratch)
        for target in TARGETS:
            objects=[]
            for label,source in [('native',unit.read_text()),('eur',candidate)]:
                obj,msg=build(directory/unit.name,target,label,directory,source+'\n'+checks+'\n',
                              unit.parent,flags[target,str(unit)])
                if not obj:
                    raise ValueError((path,msg))
                objects.append(obj)
            status,digest=compare(*objects)
            print(path,target,status,digest[:12])
            if status!='equal':
                raise ValueError(path)
