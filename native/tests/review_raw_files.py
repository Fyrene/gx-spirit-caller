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

units=['../card']
main=Path('../src/main')
path=next(main.glob('FSi_FindPath*.c')).read_text().split('\n',1)[1]
path=path.replace('int value;', 'Pair *value;').replace('int a2, int a3','Pair *a2, Pair *a3')
fast=next(main.glob('FS_OpenFileFast*.c')).read_text()
fast=fast[fast.index('typedef struct {\n    char pad0'):]
fast=fast.replace('Pair rec;', 'Pair rec; int tail[4];')
fast+=body(next(main.glob('func_02096794*.c')),'func_02096794')
conv=body(next(main.glob('FS_ConvertPathToFileID*.c')),'FS_ConvertPathToFileID')
conv=conv.replace('char ctx[0x4c];','Context store={0},*ctx=&store;').replace('FS_InitFile(ctx);','').replace('ctx, name,','ctx, (const unsigned char*)name,')
op=body(main/'FS_OpenFile.legacy.c','FS_OpenFile').replace('FS_OpenFile(','eur_open(')
read=body(main/'itcm/func_01ff8000.c','func_01ff8000').replace('func_01ff8000','eur_read')
src=Path(__file__).with_suffix('.inc').read_text()
pair(src.replace('/* OPEN */',path+fast+conv+op).replace('/* READ */',read),[])
