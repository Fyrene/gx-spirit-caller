"""Valid EUR enum domains and save views. Never project a missing valid arm."""
import re,sys
from pathlib import Path
from review_ai_choice import compare_batch

def identifiers(text,prefix):
    return set(re.findall(r'\b'+prefix+r'\w+',re.sub(r'/\*.*?\*/','',text,flags=re.S)))
inc=Path('../include/game')
kbd=(inc/'ov005_core.h').read_text().split('} KeyboardKind;')[0].rsplit('typedef enum',1)[1]
shop=(inc/'ov008_core.h').read_text().split('enum { PACK_NOT_ON_SALE,')[1].split('}')[0]
catalog=Path('pc/effects/catalog.c').read_text().splitlines()
ids={int(row.split(',')[0].split('{')[1],16) for row in catalog
     if any(token in row for token in ('Activate_func_ov002_02206780,','Resolve_func_ov002_0222831c,',
              'Activate_func_ov002_0220daa0,','Activate_Ov002_CanActivateEmbodimentOfApophis,'))}
assert ids=={0x1472,0x1636,0x172f,0x1809,0x1aca}
assert 'attr_g : 5;' in Path('../src/main/Card_GetPack.c').read_text()
assert 'PACKS = 26,' in (inc/'ov006_core.h').read_text()
def project(key,s):
    def edit(x,y,count=1):
        nonlocal s
        assert s.count(x)==count,(key,x,s.count(x))
        s=s.replace(x,y)
    def layout(check):
        nonlocal s
        assert s.startswith('{')
        s='{\n#include <stddef.h>\n_Static_assert('+check+',"save view");\n'+s[1:]
    def guard(before):
        edit('    }\n'+before,'    default: abort();\n    }\n'+before)
    if key=='Ov000_FillInNames':
        edit('(u8 *)','',8)
        edit('data_02105989','gSave.name')
        layout('offsetof(Save,name)==0x2105989-0x2104f4c && sizeof gSave.name==21')
    if key=='func_020092c8':
        edit('*(int *)(data_02105f3c + 0x874) & (1 << bit)',
             'bit<32 ? (int)((u32)gSave.unk1864 & (1u << bit)) : 0')
        layout('offsetof(Save,unk1864)==0x2105f3c+0x874-0x2104f4c && sizeof gSave.unk1864==4')
    if key=='Ov005_LoadKeyboardGraphics':
        assert identifiers(kbd,'KEYBOARD_')==set(re.findall(r'case (KEYBOARD_\w+):',s))
        edit('int bgTiles;', 'char *bgTiles;')
        edit('(int)G2_GetBG2CharPtr()', 'G2_GetBG2CharPtr()')
        guard('    Text_InitArea')
    if key=='Ov008_DrawNewSign':
        assert 'if (state <= PACK_OLD)' in s
        assert identifiers(shop,'PACK_')-{'PACK_OLD'}==set(re.findall(r'case (PACK_\w+):',s))
        guard('    Ov008_AddSprites')
    if key=='02206780':
        assert ids=={int(x,16) for x in re.findall(r'case (0x\w+):',s)}
        edit('    int r4;', '    (void)unused1;\n    int r4;')
        edit('(unsigned int)(*(unsigned short *)((char *)arg0 + 2) << 0x1F) >> 0x1F',
             '(*(unsigned short *)((char *)arg0 + 2) & 1)',4)
        guard('    if (func_ov002_021ca2c8')
    return s
negative={'Ov000_FillInNames':('from += 13','from += 12'),
          'func_020092c8':('1u << bit','2u << bit'),
          'Ov005_LoadKeyboardGraphics':('TEXT_ENTER_RECIPE_NAME','TEXT_ENTER_DECK_NAME'),
          'Ov008_DrawNewSign':('y += 4','y += 3'),
          '02206780':('r4 = 0x14','r4 = 0x13')}
compare_batch(Path(sys.argv[1]),'enum-guards',negative.keys(),project,negative)

# Re-evaluate the proof if a new caller can supply a different input domain.
import subprocess
expected={
    'func_020092c8':{'Ov006_DrawCardPack','Ov006_CountPackCards'},
    'Ov008_DrawNewSign':{'Ov008_DrawPacks'},
    'Ov005_LoadKeyboardGraphics':{'Ov005_OpenKeyboard'},
    'func_ov002_02206780':{'Ov002_CanActivateEmbodimentOfApophis','func_ov002_0220daa0',
                           'func_ov002_0222831c'}}
for t in ('host','win64'):
    found={k:set() for k in expected}
    imports=subprocess.check_output(['nm','-A','-u','build/direct/'+t+'/libgxpc.a'],text=True)
    for line in imports.splitlines():
        if line and line.split()[-1] in found:
            found[line.split()[-1]].add(line.split(':')[1].removesuffix('.o'))
    assert found==expected,found
