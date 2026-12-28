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

units=['resolve/Ov002_ResolveCollectedPower']
eur=body('../src/overlay002/Ov002_ResolveCollectedPower.c','Ov002_ResolveCollectedPower')
eur=eur.replace('Ov002_ResolveCollectedPower','original').replace('(int)self','self')
eur=eur.replace('(&self->f10)[side]','self->masks[side]').replace('self->f10','self->masks[0]').replace('self->f12','self->masks[1]')
eur=eur.replace('if(side==other->side','if(!other) missing(1); if(side==other->side').replace('missing(1); if','missing(1);\n        if')
src=Path(__file__).with_suffix('.inc').read_text()
pair(src.replace('/* ORIGINAL */',eur),[])
