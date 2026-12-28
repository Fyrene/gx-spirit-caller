"""Run from native with WINCC."""
from pathlib import Path
import os, shutil, shlex, subprocess as sp, tempfile

def body(path, name):
    s=Path(path).read_text()
    i=s.index('int '+name+'(')
    return s[i:s.index('\n}',i)+2]+'\n'

def pair(source, extra=(), cwd=None):
    with tempfile.TemporaryDirectory() as tmp:
        test=Path(tmp)/'pair.c'
        test.write_text(source)
        for target,compiler in [('host','cc'),('win64',os.environ['WINCC'])]:
            cc=shlex.split(compiler)+'-DGX_DIRECT -std=c11 -O2 -Wall -Wextra -Werror -fno-strict-aliasing -I. -Ipc -I../include -I../libs/nitro/include'.split()
            # Replace only the tested units in a private copy of each archive.
            lib=Path(tmp)/'libgxpc.a'
            shutil.copyfile(f'build/direct/{target}/libgxpc.a',lib)
            objects=[]
            for unit in ['card_shape','script_request',*extra]:
                obj=Path(tmp)/(unit+'.o')
                sp.run(cc+['-c','pc/'+unit+'.c','-o',obj],check=True)
                objects.append(obj)
            sp.run(['ar','rcsD',lib,*objects],check=True)
            exe=Path(tmp)/(target+'.exe')
            sp.run(cc+[test,lib,'-lm','-o',exe],check=True)
            sp.run((['wine'] if target=='win64' else [])+[exe],cwd=cwd,check=True)

name='func_02025f00'
ref=body('../src/main/'+name+'.c',name).replace(name,'eur').replace('Obj *','PcCardObject *')
ref=ref.replace('Req r','Request r').replace('Fill32(0, &r, 0x3c)','memset(&r,0,sizeof r)').replace('strcpy(r.name','strcpy((char *)r.name')
for off,key in zip(['w74','w7c','w80','w90','h16a'],['shape.texture','shape.texture_address','shape.palette','shape.options','flags']):
    ref=ref.replace('o->'+off,'o->'+key)
for off,key in zip(['f0','f24','f28','f30','f34'],['type','a','b','callback','arg']):
    ref=ref.replace('r.'+off,'r.'+key)
s=Path('pc/card_shape.c').read_text()
cb=s[s.index('static void func_02025fd0'):s.index('int '+name+'(')]
pc=body('pc/card_shape.c',name)
if __name__=='__main__':
    queue=body('../src/main/func_02022b74.c','func_02022b74')
    queue=queue.replace('func_02022b74(Entry *entry)', 'eur_submit(Request *entry)')
    queue=queue.replace('char *base = gScriptShared;', '').replace('Entry *e;', 'Request *e;')
    queue=queue.replace('((Queue *)(base + 0x3400))->','q.').replace('((Entry *)(base + 0x12b4))','q.entries')
    queue=queue.replace('Task_Invoke(e->data)', 'abort()') # unstaged entries only
    ref=ref.replace('func_02022b74(&r);','submitted++; accepted=eur_submit(&r);')
    src=Path(__file__).with_suffix('.inc').read_text()
    pair(src.replace('/* SOURCE */',queue+cb+ref+pc))
