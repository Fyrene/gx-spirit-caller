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

units=['card_shape','script_request']
name='func_02025f00'
ref=body('../src/main/'+name+'.c',name).replace(name,'eur').replace('Obj *','PcCardObject *')
ref=ref.replace('Req r','Request r').replace('Fill32(0, &r, 0x3c)','memset(&r,0,sizeof r)').replace('strcpy(r.name','strcpy((char *)r.name')
for off,key in zip(['w74','w7c','w80','w90','h16a'],['shape.texture','shape.texture_address','shape.palette','shape.options','flags']):
    ref=ref.replace('o->'+off,'o->'+key)
for off,key in zip(['f0','f24','f28','f30','f34'],['type','a','b','callback','arg']):
    ref=ref.replace('r.'+off,'r.'+key)
s=Path('pc/card_shape.c').read_text()
cb=s[s.index('static void func_02025fd0'):s.index('int '+name+'(')]
pc=body('pc/card_shape.c',name).replace('abort();','return -1;')
src=Path(__file__).with_suffix('.inc').read_text()
pair(src.replace('/* SOURCE */',cb+ref+pc),[])
