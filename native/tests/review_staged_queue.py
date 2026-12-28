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

units=['load_queue','script_shared','script_request']
name='LoadQueue_Run'
eur=body('../src/main/'+name+'.c',name).replace(name,'eur')
eur=eur.replace('Block *block = &gScriptShared','Requests *block = &gScriptShared.queue').replace('Entry *e','Request *e')
eur=eur.replace('gScriptShared.start','block->start').replace('gScriptShared.end','block->end')
eur=eur.replace('*e->out = e->data','staged[e->sub-targets] = e->data').replace('GraphicsLoad_Run(e->out)','pc_upload_request(e->sub,staged[e->sub-targets])')
eur=eur.replace('(int)e->name','(const char *)e->name')
src=Path('pc/load_queue.c').read_text()
num=src[src.index('static int number'):src.index('static void *Card_LoadTexture16')]
native=src[src.index('static void *load(Request'):]+body('pc/script_shared.c',name)
paths=''.join(Path('../src/main/data/data_020c'+n+'.c').read_text() for n in ('689c','68a8','68b4','68c0'))
inc=Path(__file__).with_suffix('.inc').read_text()
pair(inc.replace('/* SOURCE */',paths+eur+num+native),[])
