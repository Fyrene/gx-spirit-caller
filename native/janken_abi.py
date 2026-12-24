"""Checked views for full overlay 3 C files. Only generated headers change."""
from pathlib import Path
import re,csv
src=Path('../include/game')
out=Path('build/janken-native/game')
out.mkdir(parents=True,exist_ok=True)
def once(s,a,b):
    if s.count(a)!=1:raise ValueError(a)
    return s.replace(a,b)
symbols=Path('../config/eur/arm9/symbols.txt').read_text()
services=('Text_LoadHalfWidthFonts','Palette_MakeGradient','Text_InitArea','Text_SetLanguage',
          'Text_DrawWithOutline','Text_GetWidth','Screen_Reset','Layer_SetSpriteMapping','SpriteList_Add','SpriteList_Send','SpriteList_Clear','Touch_GetPoint','Touch_GetReleasePoint','Touch_IsHeldRaw','Touch_IsReleased',
          'Text_FreeFonts','SpriteSet_Load','SpriteSet_Free','SpriteList_Create','Touch_Init','Sound_PlayEffect','Sound_FadeOut')
with Path('build/comparison/eur.tsv').open() as f:
    rows=list(csv.DictReader(f,delimiter='\t'))
aliases=[]
for name,kind in (('gTextPalette','data'),('gTextState','bss')):
    row,=[r for r in rows if r['module']=='main' and r['kind']==kind and r['new']==name]
    if row['old']!='data_%08x'%int(row['addr'],16):raise ValueError(name)
    aliases.append(f"#define {name} {row['old']}")
for name in services:
    addr,=re.findall('^'+name+r' kind:function\(arm,size=0x\w+\) addr:0x([a-f0-9]+)',symbols,re.M)
    row,=[r for r in rows if r['module']=='main' and r['kind']=='function' and r['new']==name]
    if row['old']!='func_'+addr or int(row['addr'],16)!=int(addr,16):raise ValueError(name)
    aliases.append(f'#define {name} func_{addr}')

scene=(src/'scene2d.h').read_text()
scene=once(scene,'#include "types.h"','#include "game/types.h"\n#include "duel_card_tables.h"')
scene=once(scene,'extern int CardData_SetWork(int *gameText);','')
scene=once(scene,'int callback[4];','int callback[4]; unsigned sequenceIndex;')
(out/'scene2d.h').write_text('\n'.join(aliases)+'\n'+scene)
core=(src/'ov003_core.h').read_text()
core=once(core,'Deck_FindByName(char *deck)','Deck_FindByName(void *deck)')
core=once(core,'int gameText[15];','DuelCardTables gameText;')
core=once(core,'extern int gOv003_GameText[];','#define gOv003_GameText (&gOv003_SceneState.gameText)')
(out/'ov003_core.h').write_text(core)
# Keep the 32-bit scene key at offset zero. A native callable lives
# separately, and is accepted only for the exact EUR destination.
entry,=re.findall(r'^Duel_RunScene kind:function\(arm,size=0x\w+\) addr:(0x\w+)',symbols,re.M)
s=Path('../src/main/Scene_SetFunction.c').read_text()
s=once(s,'void *f_0;','unsigned f_0;')
s=once(s,'void Scene_SetFunction(void *arg) {','''typedef int (*NativeScene)(void);
extern int Duel_RunScene(void);
NativeScene next_scene;
_Static_assert(__builtin_offsetof(state_020057dc_t,f_b6c)==0xb6c,"scene word");
void Scene_SetFunction(NativeScene arg) {
    if (arg!=Duel_RunScene) abort();
    next_scene=arg;''')
s=once(s,'gSharedState.f_0 = arg;',f'gSharedState.f_0 = {entry};')
(out.parent/'scene_owner.c').write_text('#include <stdlib.h>\n'+s)
# The host keeps a cell bank and an element index instead of an ARM pointer
# to an eight-byte NCER record. Carry both through the call.
for unit in ('AddSprite','AddFigurePart'):
    p=Path('../src/overlay003/Ov003_'+unit+'.c')
    s=p.read_text()
    if unit=='AddSprite':
        s=once(s,'SpriteList_AddCell(engine, sprite->cell,','submit_cell(engine, sprite->cellBank, sprite->cell,')
    else:
        s=once(s,'SpriteList_AddCell(engine, firstCell + cell * CELL_SIZE,',
            'submit_cell(engine, janken->figures[side].sprites[part][animation]->cellBank, firstCell + cell,')
    (out.parent/p.name).write_text(s)
