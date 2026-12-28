"""Run from native with WINCC and the EUR image for the full RAM comparison."""
from pathlib import Path
import sys, os, shlex, subprocess as sp, tempfile

def body(path, name):
    s=Path(path).read_text()
    i=s.index('int '+name+'(')
    return s[i:s.index('\n}',i)+2]+'\n'

def pair(source, flags, rom=None):
    with tempfile.TemporaryDirectory() as tmp:
        test=Path(tmp)/'pair.c'
        test.write_text(source)
        for target,compiler in [('host','cc'),('win64',os.environ['WINCC'])]:
            cc=shlex.split(compiler)+flags+'-DGX_DIRECT -std=c11 -O2 -Wall -Wextra -Werror -fno-strict-aliasing -I. -Ipc -I../include -I../libs/nitro/include'.split()
            for unit in units: sp.run(cc+["-c","pc/"+unit+".c","-o",Path(tmp)/"unit.o"],check=True)
            exe=Path(tmp)/(target+'.exe')
            sp.run(cc+[test,f'build/direct/{target}/libgxpc.a','-lm','-o',exe],check=True)
            win=target=='win64'
            args=[('Z:' if win else '')+rom] if rom else []
            sp.run((['wine'] if win else [])+[exe]+args,cwd='build' if rom else None,check=True)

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

if len(sys.argv)>1:

    # Compare reset images with the complete native save unit on a RAM device.
    title=' '.join(Path('pc/title/ov018_title.c').read_text().split())
    assert title.count('if (!Save_DeleteAll()) abort();')==2
    assert title.count('Save_DeleteAll()')==2
    recipe=Path('../src/main/Recipe_SetAvailable.c').read_text()
    recipe=recipe[recipe.index('void Recipe_SetAvailable'):].replace('Recipe_SetAvailable','change_bit')
    recipe=recipe.replace('1 <<','1u <<').replace('val <<','(unsigned)val <<')
    exists=get('Save_Exists').replace('Save_Exists','eur_exists')
    recovery=get('Save_Read').split('if(!success) {')[1].split('}')[0]
    assert recovery.strip()=='gSaveState[3]=-1;\n        Save_DeleteAll();\n        return 1;'
    recovery='static int recover(void){'+recovery.replace('gSaveState[3]','gSaveState.f_c').replace('Save_DeleteAll','original')+'}'
    sources=helpers.replace('Save_GetChecksum','unused_checksum').replace('Recipe_SetAvailable','mark')
    sources+=exists+eur.replace('Save_Exists','eur_exists')+recovery
    src=Path(__file__).with_name('review_blank_image.inc').read_text()
    pair(src.replace('/* RECIPE */',recipe).replace('/* EUR */',sources),[],str(Path(sys.argv[1]).resolve()))
