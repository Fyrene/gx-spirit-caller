"""Compile the original duel display units against the host SDK declarations.
The loader uses a distinct ABI from the old scene build (map can be a pointer).
Its Run entry must not bind to a 32-bit-map consumer.
"""
from pathlib import Path
import re

def header():
    body=Path('../include/game/scene2d.h').read_text().split('/* A background to load. */')[1].split('} BackgroundLoad;')[0]
    assert body.count('int map;')==1
    body=body.replace('int map;', 'intptr_t map;')
    out=Path('build/duel_background.h')
    data=('#include <stdint.h>\n#include <nitro/types.h>\n'+body+''' } DuelBackgroundLoad;
int DuelBackground_Init(DuelBackgroundLoad *);
int DuelBackground_Run(DuelBackgroundLoad *);
''')
    if not out.exists() or out.read_text()!=data:out.write_text(data)
    init=Path('../src/main/GraphicsLoad_Init.c').read_text()
    init=init[:init.index('typedef struct')]+'#include "duel_background.h"\n'+init[init.index('int GraphicsLoad_Init'):]
    init=init.replace('GraphicsLoad_Init(Obj','DuelBackground_Init(DuelBackgroundLoad').replace('o, 0x28','o, sizeof *o')
    init=init.replace('o->a =','o->width =').replace('o->b =','o->height =')
    Path('build/duel_background.c').write_text(init)

def adapt(name,s):
    if name in ('022a04b0','022a0d10','022a51e0'):
        start=s.index('typedef struct { char pad[0x1c]') if name=='022a0d10' else s.index('typedef struct')
        end=s.index('} Desc;' if name=='022a0d10' else '} Obj;')
        s=s[:start]+'#include "../duel_background.h"\n'+s[s.index(';',end)+1:]
        s=re.sub(r'extern int GraphicsLoad_(Init|Run)\([^;]+;\n','',s)
        s=s.replace('GraphicsLoad_', 'DuelBackground_').replace('int dest;', 'char *dest;')
    if name=='022a04b0':
        s=s.replace('Obj d;', 'DuelBackgroundLoad d;')
        s=s.replace('d.f14 = (d.f14 & ~0xf) | 8;', 'd.layer = 8;')
        s=s.replace('d.f8 = flag ? 0 : o->buf0;', 'd.map = flag ? 0 : (intptr_t)o->buf0;')
        s=s.replace('d.f18 = (d.f18 & ~0x1c000) | 0x1c000;', 'd.extendedSlot = 7;')
        s=s.replace('d.f14 |= 0x10;', 'd.useExtendedPalette = 1;')
        s=s.replace('d.task','d.file').replace('d.fc','d.tileOffset').replace('d.f10','d.paletteOffset')
    if name=='022a0d10':
        # Same two loads. Express writes to the packed EUR descriptor by field.
        s=s.replace('unsigned int d[10];','DuelBackgroundLoad d;')
        s=s.replace('((Obj *)&d)','(&d)').replace('((Desc *)d)','(&d)').replace('(*(void **)d)','d.file')
        s=s.replace('d[2]=(int)self+0x94;', 'd.map=(intptr_t)self->f94;').replace('d[3]','d.tileOffset')
        s=s.replace('d[6]=(d[6] & ~0x1c000)|0x1c000;', 'd.extendedSlot=7;')
        s=s.replace('(*(short *)((char *)d+0x10))','d.paletteOffset')
        field='(*(unsigned short *)((char *)d+0x14))'
        s=s.replace(field+'=('+field+' & ~0xf)|','d.layer=').replace(field+'='+field+'|0x10;', 'd.useExtendedPalette=1;')
        if '((char *)d' in s or 'd[' in s:raise ValueError(name)
    if name=='022a51e0':
        s=re.sub(r'extern void (func_0208b0f0|G2x_SetBGyAffine_)\([^;]*;\n','',s)
        s=s.replace('(int)&m','&m').replace('(u32)data_ov002_022d0f','(uintptr_t)data_ov002_022d0f')
        s=s.replace('Obj o;', 'DuelBackgroundLoad o;')
        for src,dst in [('task','file'),('bg','layer'),('enable','useExtendedPalette'),('f8','map'),
                        ('fc','tileOffset'),('f10','paletteOffset'),('bank','extendedSlot')]:
            s=s.replace('o.'+src,'o.'+dst)
    # Transfer sources are host pointers. GXS_LoadOBJ destinations are byte offsets.
    if name=='022b005c':
        s=s.replace('int File_Load','void *File_Load').replace('int GraphicsFile_GetSpriteTiles','void *GraphicsFile_GetSpriteTiles')
        s=s.replace('Task_Invoke(int task)','Task_Invoke(void *task)')
        s=s.replace('int result = File_Load','void *result = File_Load').replace('int base = GraphicsFile_GetSpriteTiles','char *base = GraphicsFile_GetSpriteTiles')
    if name=='022b1494':
        s=s.replace('char *arg1','unsigned arg1').replace('char *p7','unsigned p7')
        s=s.replace('(int)p8','p8').replace('(int)p7','p7').replace('(int)(p8 +','(p8 +').replace('(int)(arg1 +','(arg1 +')
    if name=='022b1570':
        s=s.replace('022b1494(char *, char *, int)','022b1494(char *, unsigned, int)')
        s=re.sub(r'(func_ov002_022b1494\(GameText_Get\([^)]+\),)\(char \*\)',r'\1',s)
    # Character memory uses byte offsets. Text_Layout and its two main
    # wrappers still need the matching host ABI before runtime linkage.
    if name in ('022a0c1c','022a0e60','022a10fc'):
        s=s.replace('int map;', 'char *map;').replace('int pixels;', 'char *pixels;').replace('int base;', 'char *base;')
        s=s.replace('int base = G2S_', 'char *base = G2S_').replace('G2S_GetBG2CharPtr()', '(char *)G2S_GetBG2CharPtr()')
        s=s.replace('Data *d, int a, int b, int c, int e, int f','Data *d, char *a, void *b, int c, int e, int f')
        s=s.replace('*a0,int a1,int a2,int a3,int a4,int a5','*a0,char *a1,void *a2,int a3,int a4,int a5')
        s=s.replace('(int)text,pixels','text,pixels')
    if name=='022a0c1c':
        s=s.replace('void *func_ov002_021afbd4','int func_ov002_021afbd4')
        s=s.replace('int DialogText_Get','char *DialogText_Get').replace('void *obj','int obj').replace('void *best','int best')
    if name in ('022a0e60','0229f9a4.sp1p2','022ac2fc','022a215c','0229ade0'):
        s='#include <stdint.h>\n'+s
        s=s.replace('u32 text','uintptr_t text').replace('0229f9a4(struct State *,int,char *,int)','0229f9a4(struct State *,int,uintptr_t,int)')
        s=s.replace('0229f9a4(self,-kind,text,0)','0229f9a4(self,-kind,(uintptr_t)text,0)')
        s=s.replace('0229f9a4(Menu *self,int mode,int arg2','0229f9a4(Menu *self,int mode,uintptr_t arg2')
        s=s.replace('0229f9a4(struct TextState *,int,int,int)','0229f9a4(struct TextState *,int,uintptr_t,int)')
        s=s.replace('(unsigned short)(text >> 16) == 0','text < 0x10000')
        s=s.replace('(u32)DialogText_Get(text)','(uintptr_t)DialogText_Get((int)text)')
        s=s.replace('Text_DrawWithOutline(int a0,char *a1,int a2','Text_DrawWithOutline(void *a0,char *a1,void *a2')
        s=s.replace('(int)&gTextState','&gTextState').replace(')&gTextState,text,base',')&gTextState,(char *)text,base')
    if 'func_ov002_0229cfa0(' in s:
        s='#include <stdint.h>\n'+s
        s=re.sub(r'(func_ov002_0229cfa0\(char \*\w+, *)(int arg1|const char \*src|int obj)\)',r'\1uintptr_t arg1)',s)
        s=s.replace('arg1 & 0xfffe0000','arg1 >= 0x20000').replace('DialogText_Get(arg1)','DialogText_Get((int)arg1)')
        s=s.replace('0229cfa0(bufA, src)','0229cfa0(bufA, (uintptr_t)src)')
        s=s.replace('0229cfa0(temp,(int)DialogText_Get','0229cfa0(temp,(uintptr_t)DialogText_Get')
    return s
