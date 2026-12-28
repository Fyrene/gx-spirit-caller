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

import sys,struct
sys.path.insert(0,str(Path.cwd()))
from overlay_data import overlay
base,data=overlay(Path(sys.argv[1]).read_bytes(),2)
assert struct.unpack_from('<II',data,0x022cb964-base)==(65535,0x02253390)
assert struct.unpack_from('<5I',data,0x02253444-base)==(0x868,0x022cf180,0x022cf184,0x022cf188,0x022cf17c)
assert struct.unpack_from('<I',data,0x022533a8-base)[0]==0xea00001a
assert struct.unpack_from('<I',data,0x0225341c-base)[0]==0xe3570000
units=['lists/func_ov002_02253390','links/func_ov002_021b12bc','open_list']
path=Path('../src/overlay002')
eur=(path/'func_ov002_02253390.c').read_text()
eur=eur[eur.index('void func_ov002_02253390'):].replace('func_ov002_02253390','original')
eur=eur.replace('int count;', 'int count=0; (void)unused; assert(kind>=12 && kind<=15);')
sel=(path/'func_ov002_022ae744.c').read_text()
pc=Path('pc/links/func_ov002_021b12bc.c').read_text().replace('Ov002_OpenCardList','record_open').replace('func_ov002_021b12bc','perform')
src=Path(__file__).with_suffix('.inc').read_text()
pair(src.replace('/* SOURCES */',sel+eur+pc),['-I../src/overlay002'])
