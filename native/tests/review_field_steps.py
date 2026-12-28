"""Private reference for field register motion and graphics descriptor batches."""
from pathlib import Path
import sys,struct,subprocess as sp,os,shlex,re
from review_ai_choice import compare_batch
sys.path.insert(0,str(Path(__file__).resolve().parents[1]))
from overlay_data import overlay

rom=Path(sys.argv[1]).resolve()
out=Path(sys.argv[2]).resolve()
base,image=overlay(rom.read_bytes(),2)
labels=struct.unpack_from('<6I',image,0x22cbab4-base)
assert labels==(0x22cbae4,0x22cbb00,0x22cbb00,0x22cbb38,0x22cbacc,0x22cbb1c)
def project(key,s):
    for i,field in enumerate(('state','index','step','timer')):
        s=s.replace(f'p[{i}]','p->'+field)
    for x,y in [('(int)gSave.mode','pc_field_layout()'),('*(volatile u32 *)0x04001000','SUB_DISPLAY'),
                ('*(volatile u16 *)0x0400100e','SUB_BG3'),('*(volatile u16 *)0x04001050','SUB_BLEND'),
                ('(int *)0x04001050','&SUB_BLEND'),('(volatile u16 *)0x04001050','&SUB_BLEND'),
                ('(int)&m','&m'),('(u32)data_ov002_', '(uintptr_t)data_ov002_'),
                ('(data_ov002_022d1410,','(&data_ov002_022d1410,')]:
        s=s.replace(x,y)
    assert '0x0400' not in s and 'p[' not in s
    return s
neg={'022a4a30':('p->timer >= 32','p->timer >= 31'),
     '022a4ed8':('p->step < 48','p->step < 47')}
compare_batch(out,'field-steps',neg.keys(),project,neg)

text='''#include "field_setup.h"
#include "graphics.h"
#include "card_text.h"
#include <nitro/gx_load.h>
extern unsigned char host_io[8192];
'''
for key in ('022a37c4','022aacc0','0229f57c'):
    s=Path('../src/overlay002/func_ov002_'+key+'.c').read_text()
    s=s[s.index('void func_ov002_'+key):].replace('void func_ov002_','void eur_')
    for label in sorted(set(re.findall(r'data_ov002_\w+',s))-{'data_ov002_022cbab4'}):
        text+=f'extern char {label}[];\n'
    s=s.replace('Obj x;', 'BackgroundLoad x;').replace('Obj y;', 'BackgroundLoad y;')
    s=s.replace('Desc ', 'BackgroundLoad ').replace('(Obj *)','')
    for a,b in [('task','file'),('f8','map'),('src','map'),('fc','tileOffset'),
                ('dst','tileOffset'),('size','paletteOffset'),('f10','paletteOffset'),
                ('kind','layer'),('enable','useExtendedPalette')]:
        s=re.sub(r'\.'+a+r'\b','.'+b,s)
    if key=='022a37c4':
        s=s.replace('unsigned int flags = y.flags;', '')
        s=re.sub(r'([xy])\.flags = .*?\| ([789]);',r'\1.layer = \2;',s)
        s=s.replace('.flags |= 0x10;', '.useExtendedPalette = 1;')
        s=re.sub(r'x\.f18 = .*?\| (0x[8c]000);',r'x.extendedSlot = \1 >> 14;',s)
        s=s.replace('y.f18 &= ~0x1c000;', 'y.extendedSlot=0;')
    if key=='022aacc0':
        s=s.replace('int unused0) {','void *unused0) {\n (void)unused0;')
        s=s.replace('*)0x04001010','*)(host_io+0x1010)').replace('*)0x04001008','*)(host_io+0x1008)')
        s=re.sub(r'([a-e])\.flags=\(\1.flags & ~15\)\|5;',r'\1.layer=5;',s)
        s=s.replace('.flags |= 0x10;', '.useExtendedPalette=1;')
        s=s.replace('.mode &= ~0x1c000;', '.extendedSlot=0;')
    if key=='0229f57c':
        text+='static const char *files[]={'+','.join('"'+image[a-base:image.index(0,a-base)].decode()+'"' for a in labels)+'};\n'
        s=s.replace('Self *self','PcMenu *self').replace('data_ov002_022cbab4','files')
        s=s.replace('.mode=', '.extendedSlot=').replace('gTextPalette','pc_text_palette()')
        for x,y in [('f0','active'),('f68','entries'),('f70','ids'),('f194','options'),
                    ('arr[j].f0','buttons[j].f0'),('arr[j].f18','buttons[j].state')]:
            s=s.replace('self->'+x,'self->'+y)
    text+=s+'\n'
from review_map_layers import reference
text+=reference(image,base)
unit=out/'reference.c'
unit.write_text(text)
for t,cc in [('host','cc'),('win64',os.environ['WINCC'])]:
    win=t=='win64'
    exe=out/(t+'.exe')
    sp.run(shlex.split(cc)+['-DGX_DIRECT','-std=c11','-O2','-Wall','-Wextra','-Werror',
        '-fno-strict-aliasing','-I.','-Ipc','-I../include','-I../libs/nitro/include',
        'tests/review_field_steps.c',unit,'build/direct/'+t+'/libgxpc.a','-lm','-o',exe],check=True)
    sp.run((['wine'] if win else [])+[exe,('Z:' if win else '')+str(rom)],cwd='build/solo',check=True)
