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

units=['links/activation_ai','resolve/func_ov002_02244554']
a=Path('../src/overlay002/func_ov002_0227ddf8.c').read_text()
a=a[:a.index('extern int')]+a[a.index('int func_ov002_0227ddf8('):]
a=a.replace('func_ov002_0227ddf8','eur_ai').replace('(int)self','(void *)self')
for suffix,offset in [('16c',0),('178',12),('17c',16),('1a2',54)]:
    a=a.replace('data_ov002_022cf'+suffix,'((char *)&data_ov002_022cf16c+'+str(offset)+')')
a=a.replace('case 0x1181:', '/* fall through */\n    case 0x1181:')
a=a.replace('func_ov002_02296fa4(self,0)','test_func_ov002_02296fa4((void *)self,NULL)')
a=a.replace('(self,','((void *)self,').replace('(self)','((void *)self)').replace('&buf)','(void *)&buf)')
b=body('../src/overlay002/func_ov002_02244554.c','func_ov002_02244554')
b=b.replace('func_ov002_02244554','eur_copy').replace('int arg1','void *arg1')
b=b.replace('data_ov002_022ce288.state','(*(int *)((char *)&data_ov002_022ce288+0x5b4))')
src=Path(__file__).with_suffix('.inc').read_text()
pair(src.replace('/* SOURCES */',a+b),[])
