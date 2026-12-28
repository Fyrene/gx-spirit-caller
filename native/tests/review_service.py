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

units=['../io_clock']
names=['OS_IsAlarmAvailable','OS_IsThreadAvailable','func_020931e8','func_02037ab8','func_02088d7c','func_02038984']
eur='\n'.join(Path('../src/main/'+n+'.c').read_text() for n in names)
for n in names: eur=eur.replace(n,'eur_'+n)
eur=eur.replace('*(volatile unsigned short *)0x04000006','line()')
pc=Path('pc/sector_read.inc').read_text().replace('scanline()', 'line()').replace('func_02091768','OS_Sleep')
src=Path(__file__).with_suffix('.inc').read_text()
pair(src.replace('/* SOURCES */',eur+pc),[])
