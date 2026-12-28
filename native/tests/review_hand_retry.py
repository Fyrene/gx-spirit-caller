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

name='func_ov002_0226b400'
units=['request/'+name,'request/filters']
ref=body('../src/overlay002/'+name+'.c',name).replace(name,'eur')
ref=ref.replace('void *side','int side').replace('(void *)(f2 != 0)','(f2 != 0)')
ref=ref.replace('(int)func_ov002_0226b2b8','0x0226b2b8')
ref=ref.replace('index >= data_', 'index >= (u32)data_')
ref=ref.replace('case 1:', '/* fall through */ case 1:')
cfg=Path('../config/eur/arm9/overlays/ov002')
assert 'from:0x0226b738 kind:load to:0x0226b2b8' in (cfg/'relocs.txt').read_text()
table=Path('pc/request/filters.c').read_text()
assert table.count(', func_ov002_0226b2b8}') == 1
assert '{0x0226b2b8, 9, func_ov002_0226b2b8}' in table
src=Path(__file__).with_suffix('.inc').read_text()
pair(src.replace('/* SOURCE */',body('pc/request/filters.c','pc_request_reference')+ref+
                 body('pc/request/'+name+'.c',name)),[])
