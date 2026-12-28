"""Run from native with WINCC. Compare the camera pool and geometry setup."""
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

import re
unit='../src/main/func_02023274.c'
text=Path(unit).read_text()
pool=text[text.index('typedef struct { int active'):text.index('typedef struct { char pad')]
eur=body(unit,'func_02023274').replace('func_02023274','eur_init')
allocator=Path('../src/main/NNS_FndInitAllocatorForExpHeap.legacy.c').read_text()
allocator=allocator.replace('extern unsigned char data_020beea4[];', 'static unsigned char data_020beea4[4];')
eur=eur.replace('data_02104f1c.context','1')
eur+= '\n'
depth=Path('../src/main/func_0208e4d0.c').read_text()
eur=depth[depth.index('void func_0208e4d0('):]+'\n'+eur
eur=re.sub(r'\*\(([^)]+)\)0x0400([0-9a-f]{4})',r'*(\1)(host_io+0x\2)',eur)
template=Path(__file__).with_suffix('.inc').read_text()
pair('geometry_init','',template.replace('/* EUR */',pool+'static Pool data_0219a8dc;\n'+allocator+eur),[])
