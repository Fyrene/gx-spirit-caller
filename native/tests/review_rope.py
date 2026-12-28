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

units=['resolve/Ov002_StartRopeOfLife']
eur=body('../src/overlay002/Ov002_StartRopeOfLife.c','Ov002_StartRopeOfLife')
eur=eur.replace('Ov002_StartRopeOfLife','original').replace('struct Obj','struct Wide').replace('(void *)side','side')
pc=Path('pc/resolve/Ov002_StartRopeOfLife.c').read_text()
wide=pc[pc.index('struct Obj'):pc.index('_Static_assert')].replace('Obj','Wide').replace('[8]','[32]')
listing=Path('../src/overlay002/Ov002_ListCardsForRopeOfLife.c').read_text()
listing=listing.replace('data_ov002_022ce288','queue').replace('data_ov002_022ce884','events').replace('data_ov002_022cf16c','players')
listing=listing.replace('int unused2) {','int unused2) { (void)unused1; (void)unused2;')
src=Path(__file__).with_suffix('.inc').read_text()
pair(src.replace('/* ORIGINAL */',wide+eur+listing),[])
