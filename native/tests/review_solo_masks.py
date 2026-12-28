"""Run from native with WINCC. Valid trigger and zone masks."""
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

units=[]
sources=[]
for folder,key in [('activate','02206eb0'),('resolve','02216a08'),('resolve','0221e194')]:
    name='func_ov002_'+key
    units.append(folder+'/'+name)
    path='../src/overlay002/'+name+'.c'
    s=body(path,name).replace(name,'eur_'+key)
    if key=='02206eb0':
        s=s.replace('(unsigned int)(*(unsigned short *)((char *)arg0 + 2) << 0x1F) >> 0x1F',
                    '(int)(((unsigned)*(unsigned short *)((char *)arg0 + 2) << 31) >> 31)')
    if key=='02216a08':
        s=s.replace('(int)self','self').replace('1 << (side','1u << (side')
        assert Path(path).read_text().split('extern')[0].strip()==Path('pc/'+units[-1]+'.c').read_text().split('extern')[0].strip()
    if key=='0221e194':
        s=Path(path).read_text().split('extern')[0].replace('entries[1]','entries[5]')+s.replace('1 << (hi','1u << (hi')
    sources.append('#include "pc/'+units[-1]+'.c"\n'+s)
pair(Path(__file__).with_suffix('.inc').read_text().replace('/* SOURCES */','\n'.join(sources)),[])
