"""Run from native with WINCC."""
from pathlib import Path
import os, shlex, subprocess as sp, tempfile

def body(path, name):
    s=Path(path).read_text()
    i=s.index('int '+name+'(')
    return s[i:s.index('\n}',i)+2]+'\n'

def pair(source, flags):
    with tempfile.TemporaryDirectory() as tmp:
        test=Path(tmp)/'pair.c'
        test.write_text(source)
        for target,compiler in [('host','cc'),('win64',os.environ['WINCC'])]:
            cc=shlex.split(compiler)+flags+'-DGX_DIRECT -std=c11 -O2 -Wall -Wextra -Werror -fno-strict-aliasing -I. -Ipc -I../include -I../libs/nitro/include'.split()
            for unit in units: sp.run(cc+["-c","pc/"+unit+".c","-o",Path(tmp)/"unit.o"],check=True)
            exe=Path(tmp)/(target+'.exe')
            sp.run(cc+[test,f'build/direct/{target}/libgxpc.a','-lm','-o',exe],check=True)
            sp.run((['wine'] if target=='win64' else [])+[exe],check=True)

import re
units=['script_screen','script_providers']
def eur(id):
    fn='func_0202'+id
    s=body('../src/main/'+fn+'.c',fn)
    s=re.sub(r'0x0400([0-9a-f]{4})',r'(host_io+0x\1)',s)
    s=re.sub(r'Obj(?:0202ab64|0202aba0)? \*','PcScreenScript *',s)
    s=s.replace('p->kind','p->window').replace('(Acec *)o','o')
    return s
enable=eur('abdc')
masks=eur('acec').replace('o->mode','o->window').replace('o->x','(u16)o->inside').replace('o->y','(u16)o->outside')
modes=(eur('ab64')+eur('aba0')).replace('f_d8','mode').replace('f_de','inside').replace('f_e0','outside')
modes=modes.replace('self->f_ea |= 2','self->visible = 1').replace('self->f_ea &= ~2','self->visible = 0')
update=eur('a320').replace('func_0202a320','eur_step').replace('o->pc','o->state.pc').replace('o->count','o->state.timer')
update=update.replace('(Entry **)&o->state.pc','&o->state').replace('(char *)o','&o->state').replace('Vec *','PcMotionVector *')
update=update.replace('.v=','.vector=').replace('.flag)','.active)').replace(' << 4',' * 16')
for key,v in zip('dc de e0 e2 e4 e6 e8'.split(),'window inside outside engine top bottom blend'.split()):
    update=update.replace('o->'+key,'o->'+v)
draw=eur('a718').replace('func_0202a718','eur_draw').replace('o->enabled','o->active')
draw=draw.replace('o->a;','(u16)o->top;').replace('o->b;','(u16)o->bottom;')
for i in range(12):
    draw=draw.replace('o->x%x'%(0x68+4*i),'o->v%d.%s'%(i//3,'xyz'[i%3]))
draw=draw.replace('x0 << 8','(unsigned)x0 << 8').replace('y0 << 8','(unsigned)y0 << 8')
pc=Path('pc/script_screen.c').read_text()
pc=pc[pc.index('static unsigned short *reg'):pc.index('/* 0202a998')]+pc[pc.index('static void window_enable'):pc.index('int func_0202a1cc')]+pc[pc.index('int pc_update_screen'):]
pc+=body('pc/script_providers.c','func_0202a320')
video=Path('video_memory.c').read_text()
for fn in ('G2x_SetBlendAlpha_','GXx_SetMasterBrightness_'):
    i=video.index('void '+fn)
    pc=video[i:video.index('\n}',i)+2]+'\n'+pc
src=Path(__file__).with_suffix('.inc').read_text()
pair(src.replace('/* SOURCE */',pc+enable+masks+modes+update+draw),[])
