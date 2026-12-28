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

units=['save/game_save']
def get(n):return body('../src/main/'+n+'.c',n)
helpers=''.join(get(n) for n in ('Save_EraseBlocks','Save_EraseFriends','Save_WriteRecipe','Save_EraseRecipe'))
helpers=helpers.replace('gSaveState[1]','gSaveState.error').replace('(int)&','(uintptr_t)&').replace('(int)(char *)','(uintptr_t)(char *)')
helpers=helpers.replace('(int)header','(uintptr_t)header').replace('(int)p,','(uintptr_t)p,')
helpers=helpers.replace('(int)zeros','(uintptr_t)zeros')
eur=get('Save_DeleteAll').replace('Save_DeleteAll','original')
pc=Path('pc/save/game_save.c').read_text()
struct=next(line for line in pc.splitlines() if line.endswith('} Block;'))
address=next(line for line in pc.splitlines() if line.startswith('static unsigned address('))
src=Path(__file__).with_suffix('.inc').read_text()
pair(src.replace('/* SOURCES */',struct+address+helpers+eur+body('pc/save/game_save.c','Save_DeleteAll')),[])
