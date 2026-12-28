"""Rebind keyboard, background and story views in independent EUR bodies."""
from pathlib import Path
import sys
from review_owners import section
from review_ai_choice import compare_batch
sys.path.insert(0,str(Path(__file__).resolve().parents[1]))
from overlay_data import overlay

base,data=overlay(Path(sys.argv[1]).read_bytes(),5)
for target in ('host','win64'):
    for name,address,size,kind in [('gOv005_KeyboardButtons',0x21b1a44,100,'.data'),
            ('gOv005_KeyboardColours',0x21b1568,20,'.rodata' if target=='host' else '.rdata')]:
        unit=Path('build/direct')/target/'creation'/(name+'.o')
        assert section(unit,name,size,kind)[1]==data[address-base:address-base+size],name
assert 'BG_WIDTH_512 | BG_256_COLOURS | BG_MAP(30)' in Path('pc/closet/Ov017_InitCloset.c').read_text()
assert 'unsigned dst=(block ? block*1024 : first/2)+(dy%32)*32+dx%32;' in Path('text_bg_upload.h').read_text()
for y in range(15,24):
    for x in range(20):
        dx=32+12+x
        assert dx<64 and 2*((dx//32)*1024+y*32+dx%32)==2048+2*(y*32+12+x)
def project(key,s):
    def edit(x,y,count=1):
        nonlocal s
        assert s.count(x)==count,(key,x,s.count(x))
        s=s.replace(x,y)
    assert s.startswith('{')
    checks=[]
    if key=='Ov005_AddKeyboardSprites':
        edit('FourColours colours;', 'const u16 *colours=gOv005_KeyboardColours.colours;')
        edit('    colours = gOv005_KeyboardColours;', '')
        edit('colours.colours, 4','colours, 4')
        edit('data_ov005_021b1a76','&gOv005_KeyboardButtons[BUTTON_RETURN]')
        checks=['BUTTON_RETURN*sizeof(Button)==0x21b1a76-0x21b1a44',
                'offsetof(KeyboardKey,colours)==0 && sizeof gOv005_KeyboardColours.colours==8']
    if key=='Ov017_ShowEffectWindow':
        edit('load.map = (int)G2_GetBG2ScrPtr() + MAP_SIZE;\n    load.x = 12;',
             'load.x = 32 + 12;')
        checks=['MAP_SIZE==2048']
    if key=='func_020125ac':
        fields='unkb84 duelType duelStep timedDuel timeLimit unkbbc[0] unkbbc[1] unkbc4[0] unkbc4[1] random player controls[0] controls[1] firstPlayer'.split()
        offsets='b84 b88 ba0 bb0 bb4 bbc bc0 bc4 bc8 c38 c3c c40 c44 c48'.split()
        for addr,field in zip(offsets,fields,strict=True):
            edit('gSharedState.f_'+addr,'gSharedState.'+field)
            checks.append('offsetof(SharedState,'+field+')==0x'+addr+' && sizeof gSharedState.'+field+'==4')
        s='{\n(void)unused;'+s[1:]
    return '{\n#include <stddef.h>\n'+''.join('_Static_assert('+x+',"view");\n' for x in checks)+s[1:]
neg={'Ov005_AddKeyboardSprites':('[BUTTON_RETURN]','[BUTTON_SCROLL]'),
     'Ov017_ShowEffectWindow':('32 + 12','32 + 11'),
     'func_020125ac':('Duelist_ChooseDeck(0x26','Duelist_ChooseDeck(0x25')}
compare_batch(Path(sys.argv[2]),'local-views',neg.keys(),project,neg)
