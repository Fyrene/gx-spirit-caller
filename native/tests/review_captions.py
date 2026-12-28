"""Compile untouched EUR caption loops with native providers and pointer widths."""
from pathlib import Path
import sys,subprocess as sp,os,shlex

rom=Path(sys.argv[1]).resolve()
out=Path(sys.argv[2]).resolve()
out.mkdir(parents=True,exist_ok=True)
text='''#include "font.h"
#include "field_draw.h"
#include "card_readers.h"
#include <nitro/g2.h>
#include <nitro/mi.h>
typedef struct { unsigned short player:1,type:5,sub:8,rest:2; } Input;
extern int data_ov002_022cd73c[],func_ov002_021b00e8(int,int);
'''
for key in ('022ab0a4','022ab294'):
    s=Path('../src/overlay002/func_ov002_'+key+'.c').read_text()
    s=s[s.index('void func_ov002_'+key):].replace('void func_ov002_','void eur_')
    for x,y in [('(int)gSave.mode','(int)pc_field_layout()'),('value != self[0]','value != (unsigned)self[0]'),
                ('data_ov002_022cd73c.f4','data_ov002_022cd73c[1]'),('gTextState[2]','(unsigned)gTextState.x'),
                ('(int)DialogText_Get','DialogText_Get'),('(int)(base','(base')]:
        s=s.replace(x,y)
    for t in ('state_t','obj_t','Arg_02005188'):
        s=s.replace('('+t+' *)gTextState','&gTextState')
    text+=s+'\n'
unit=out/'reference.c'
unit.write_text(text)
for t,cc in [('host','cc'),('win64',os.environ['WINCC'])]:
    win=t=='win64'
    exe=out/(t+'.exe')
    sp.run(shlex.split(cc)+['-DGX_DIRECT','-std=c11','-O2','-Wall','-Wextra','-Werror',
        '-fno-strict-aliasing','-I.','-Ipc','-I../include','-I../libs/nitro/include',
        'tests/review_captions.c',unit,'build/direct/'+t+'/libgxpc.a','-lm','-o',exe],check=True)
    sp.run((['wine'] if win else [])+[exe,('Z:' if win else '')+str(rom)],cwd='build/solo',check=True)
