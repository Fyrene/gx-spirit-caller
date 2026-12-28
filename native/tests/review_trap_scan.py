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

name='func_ov002_022555a4'
units=['links/'+name]
base='../src/overlay002/'
pc=Path('pc/'+units[0]+'.c').read_text()
ref=Path(base+name+'.c').read_text()
types=ref[0:ref.index('extern char')]
ref=body(base+name+'.c',name).replace(name,'eur').replace(' char *base;','')
ref=ref.replace('data_ov002_022d016c.w','D.turnPlayer').replace('data_ov002_022cf16c','((char *)&D)').replace('(int)&n','&n')
wrap=''
for n in ['Ov002_DestroySlots','Ov002_DestroySlot','func_ov002_021ded54']:
    wrap+=body(base+n+'.c',n).replace('int arg0','struct Node *arg0').replace('int a,','struct Node *a,').replace('Ov002_MoveSlotsByEffect','observed')
inc=Path(__file__).with_suffix('.inc').read_text()
inc=inc.replace('/* FIND */',Path(base+'Ov002_FindCard.c').read_text().replace('card->index*2','card->index*2u').replace('int p, j;', 'int p; unsigned j;'))
pair(types+inc.replace('/* SOURCE */',wrap+ref+pc),['-Ipc/links'])
