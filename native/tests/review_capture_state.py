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

units=['effect_audio']
main=Path('../src/main')
setup=next(main.glob('func_0208aec8*.c')).read_text()
setup=setup[setup.index('void func_0208aec8(int arg0) {'):]
setup=setup.replace('*(void **)((char *)&data_021023c0 + 4)','callback').replace('int result = OS_RestoreIrq(irq);','OS_RestoreIrq(irq);')
eur=(main/'func_020379f8.c').read_text().replace('func_020379f8','original')
filters=''
for fn in ['func_0208ac90','func_0208aa98','func_0208aa50']:
    code=next(main.glob(fn+'*.c')).read_text().split('\n',1)[1]
    code=code.replace('State','State_'+fn).replace(fn+'(', 'eur_'+fn+'(')
    code=code.replace('i < remaining','(unsigned)i < remaining').replace('i < 24 - remaining','(unsigned)i < 24 - remaining')
    filters+=code+'\n'
src=Path(__file__).with_suffix('.inc').read_text()
pair(src.replace('/* ORIGINAL */',setup+eur).replace('/* FILTERS */',filters),[])
