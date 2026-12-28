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
            win=target=='win64'
            sp.run((['wine'] if win else [])+[exe,('Z:' if win else '')+rom],cwd='build/solo',check=True)

import sys
rom=str(Path(sys.argv[1]).resolve())
units=['deck/Ov006_MoveSelectedCard']
name='Ov006_MoveSelectedCard'
ref=body('../src/overlay006/'+name+'.c',name).replace(name,'eur_move').replace('int limit;', 'int limit=-1;')
pc=body('pc/deck/'+name+'.c',name).replace(name,'pc_move')
inp=Path('../src/overlay006/Ov006_UpdateListInput.c').read_text()
start=inp.index('} else if (touched.kind == TOUCH_COPY)')
drag=inp[inp.index('page->dragFrom',start):inp.index(';',inp.index('page->dragFrom',start))+1]
start=inp.index('} else if (dropped.kind == TOUCH_LIST)')
drop=inp[inp.index('page->request.kind',start):inp.index('}',start+1)].strip()
src=Path(__file__).with_suffix('.inc').read_text()
pair(src.replace('/* MOVES */',ref+pc).replace('/* DRAG */',drag).replace('/* DROP */',drop),['-Ipc/deck'])
