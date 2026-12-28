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

units=['message/attack']
import sys,struct,json
sys.path.insert(0,str(Path.cwd()))
from overlay_data import overlay
base,data=overlay(Path(sys.argv[1]).read_bytes(),2)
fmt=data[0x022ccfd8-base:].split(b'\0',1)[0].decode()
assert all(len(fmt%i)<32 for i in range(8192))
lines=[]
for i in range(18):
    values=struct.unpack_from('<5h2xIII',data,0x022cce28-base+24*i)
    fields=','.join(map(str,values[2:5]))
    lines.append(f'rows[{i}]=(PcAttackEffect){{{values[0]},{values[1]},{{{fields}}},{{0}}}};')
    for j,p in enumerate(values[5:]):
        v=[]
        for k in range(5):
            n=struct.unpack_from('<h',data,p-base+2*k)[0]
            v.append(n)
            if n<0:break
        assert v[-1]<0
        lines.append('static short l%d%d[]={%s};'%(i,j,','.join(map(str,v))))
        lines.append(f'rows[{i}].lists[{j}]=l{i}{j};')
pc=Path('pc/message/attack.c').read_text()
pc=pc[pc.index('int func_ov002_022b9544'):]
raw=Path('../src/overlay002/func_ov002_022b9da4.c').read_text()
ref=raw[raw.index('typedef struct { int key'):raw.index('extern struct')]+raw[raw.index('int func_ov002_022b9da4'):]
ref=ref.replace('func_ov002_022b9da4','reference').replace('gOv002_Battle','battle').replace('data_ov002_022cf16c','players')
ref=ref.replace('data_ov002_022cd73c.player','me_index').replace('data_ov002_022d1af8','hud')
ref=ref.replace('data_ov002_022cce28','table').replace('data_ov002_022d28fc','pool')
ref=ref.replace('data_020cd460','82').replace('data_020cd040','81')
ref=ref.replace('func_ov002_022b9420','ref_view').replace('func_ov002_022b9544','ref_timing')
ref=ref.replace('func_ov002_022bdb88','ref_effect')
ref=ref.replace('first == me ?', 'first == (unsigned)me ?')
types,fn=ref.split('int reference(')
src=Path(__file__).with_suffix('.inc').read_text()
src=src.replace('/* TYPES */',types).replace('/* DATA */','\n'.join(lines)).replace('/* FORMAT */',json.dumps(fmt))
pair(src.replace('/* EUR */','int reference('+fn).replace('/* PC */',pc),[])
