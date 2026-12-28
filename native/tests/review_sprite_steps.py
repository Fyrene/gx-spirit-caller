"""Run from native with the EUR image and WINCC."""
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
            sp.run((['wine'] if target=='win64' else [])+[exe,("Z:" if target=="win64" else "")+str(Path(sys.argv[1]).resolve())],cwd="build/solo",check=True)

import sys,re
units=['sprite_update','sprite_image','cell_player','sprite_palette']
fn='func_0202884c'
ref=body('../src/main/'+fn+'.c',fn).replace(fn,'eur').replace('Obj *o','PcScriptSprite *o')
fields=dict(zip('script timer pos state h18e h190 h8c b0 b1 b2 b3 b5 b6 x y xx yy'.split(),
                'state.pc state.timer position motion priority slot frame active visible single blend wait busy image.tile image.palette set.tile set.palette'.split()))
ref=re.sub(r'o->(\w+)',lambda m:'o->'+fields.get(m[1],m[1]),ref)
ref=ref.replace('Vec *','PcMotionVector *').replace('.v=','.vector=').replace('motion.flag','motion.active').replace('<<4;','*16;')
ref=ref.replace('(Entry **)o','&o->state').replace('(char *)o','&o->state').replace('q.id=(int)o','q.id=o')
for tag,bank,key in [('Arg','images','arg'),('Input','sets','input')]:
    ref=ref.replace('('+tag+' *)o->state.pc[1]',bank)
    ref=ref.replace('o->'+key+'=a','o->record=(unsigned *)a')
    ref=ref.replace('o->'+key+'->','((const '+tag+' *)o->record)->')
ref=ref.replace('func_0202928c','image_load').replace('func_020296cc','set_load')
ref=ref.replace('o->name=','*(o->single?&o->image.name:&o->set.picture)=')
ref=ref.replace('(void *)s[1]','paths[s[1]]').replace('((void **)o->state.pc[1])[i]','paths[i]')
ref=ref.replace('(void *)size','size').replace('(int)p,size','p,size').replace('!=0x80000000','!=(int)0x80000000')
pc=Path('pc/sprite_update.c').read_text()
pc=pc[pc.index('static int read_arg'):].replace(fn,'native_step')
pc=pc.replace('duel_sprite_at','lookup').replace('duel_sprite_path','path_at').replace('duel_path_ref','indexed_path')
src=Path(__file__).with_suffix('.inc').read_text()
pair(src.replace('/* SOURCE */',ref+pc),[])
