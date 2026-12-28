"""Run from native with WINCC. Compare the two card animation commands."""
from pathlib import Path
import os, shlex, subprocess as sp, tempfile

def body(path, name):
    s=Path(path).read_text()
    i=s.index('int '+name+'(')
    return s[i:s.index('\n}',i)+2]+'\n'

def pair(unit, directory, source, flags):
    with tempfile.TemporaryDirectory() as tmp:
        test=Path(tmp)/'pair.c'
        test.write_text(source)
        for target,compiler in [('host','cc'),('win64',os.environ['WINCC'])]:
            cc=shlex.split(compiler)+flags+'-DGX_DIRECT -std=c11 -O2 -Wall -Wextra -Werror -fno-strict-aliasing -I. -Ipc -I../include -I../libs/nitro/include'.split()
            sp.run(cc+['-c','pc/'+directory+unit+'.c','-o',Path(tmp)/'unit.o'],check=True)
            exe=Path(tmp)/(target+'.exe')
            sp.run(cc+[test,f'build/direct/{target}/libgxpc.a','-lm','-o',exe],check=True)
            sp.run((['wine'] if target=='win64' else [])+[exe],check=True)

unit='pc/card_model.c'
eur=body('../src/main/func_0202695c.c','func_0202695c').replace('func_0202695c','eur_dispatch')
drop=body('../src/main/func_02026d50.c','func_02026d50').replace('func_02026d50','eur_drop')
# Widen the lookup and map the borrowed pointer offset to the owner vector.
start=drop.index('        char *base')
end=drop.index('\n    }',start)
assert 'base + idx * 4 + 0x98' in drop[start:end]
drop=drop[:start]+'        v = related(p->h14)->resources[1+idx];'+drop[end:]
pc=Path(unit).read_text()
headers=pc[:pc.index('extern int Script_SetSharedValue')]
dispatch=pc[pc.index('void func_0202695c'):pc.index('/* Main 02026b38')]
src=Path(__file__).with_suffix('.inc').read_text()
pair('card_model','',headers+src.replace('/* SOURCES */',eur+drop+dispatch+body(unit,'func_02026d50')),[])
