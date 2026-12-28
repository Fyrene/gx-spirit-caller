"""Run from native with WINCC and the EUR image."""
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
            if directory=="commands/": sp.run(cc+["-c","pc/commands/attack_direct.c","-o",Path(tmp)/"direct.o"],check=True)
            exe=Path(tmp)/(target+'.exe')
            sp.run(cc+[test,f'build/direct/{target}/libgxpc.a','-lm','-o',exe],check=True)
            sp.run((['wine'] if target=='win64' else [])+[exe],check=True)

import sys,struct
sys.path.insert(0,str(Path.cwd()))
from overlay_data import overlay
base,data=overlay(Path(sys.argv[1]).read_bytes(),2)
def orig(name):
    return Path('../src/overlay002/'+name+'.c').read_text()
a=orig('Ov002_CommandAttackDirectly')
a=a[:a.index('extern State')]+a[a.index('void Ov002_CommandAttackDirectly'):]
a=a.replace('u32 p;', 'uintptr_t p;').replace('p = (u32)', 'p = (uintptr_t)')
b=orig('Ov002_CommandCycleHandHighlight')
b=b[b.index('void Ov002_CommandCycleHandHighlight'):]
src=Path(__file__).with_name('review_attack_commands.inc').read_text()
flags=['-Ipc/commands']
# Compile both complete command units separately.
pair('Ov002_CommandCycleHandHighlight','commands/',src.replace('/* EUR */',a+b.replace('data_ov002_022ce950','((char *)&q)')),flags)
raw=data[0x022cce28-base:0x022cce28-base+432]
lines=['static unsigned char raw[]={'+','.join(map(str,raw))+'};']
for i in range(18):
    key,*refs=struct.unpack_from('<h8xIII',raw,i*24+2)
    lines.append(f'rows[{i}].key={key};')
    for j,p in enumerate(refs):
        v=[]
        for k in range(5):
            n=struct.unpack_from('<h',data,p-base+2*k)[0]
            v.append(n)
            if n<0:break
        assert v[-1]<0
        lines.append('static short l%d%d[]={%s};'%(i,j,','.join(map(str,v))))
        lines.append(f'rows[{i}].lists[{j}]=l{i}{j};')
        lines.append(f'memcpy(&data_ov002_{p:08x},l{i}{j},sizeof l{i}{j});')
eur=orig('func_ov002_022b9544').replace('data_ov002_022cce28','rows').replace('func_ov002_022b9544','eur_hit')
pc=Path('pc/message/attack.c').read_text().split('#include "states.h"')[0]
pc+=body('pc/message/attack.c','func_ov002_022b9544')
test=Path(__file__).with_name('review_attack_frames.inc').read_text()
pair('attack','message/',test.replace('/* SOURCES */',eur+pc).replace('/* DATA */','\n'.join(lines)),['-Ipc/message'])

# BL Ov002_AddToExtraDeck, then pop without disturbing r0.
assert struct.unpack_from('<2I',data,0x21c37c4-base)==(0xebffda87,0xe8bd80f8)
assert 0x21c37c4+8+4*(0xffda87-0x1000000)==0x21ba1e8
assert struct.unpack_from('<7I',data,0x21ba214-base)==(
    0xe7940005,0xe2800001,0xe7840005,0xe8bd8038,0x868,0x22cf184,0x22cf16c)
eur=body('../src/overlay002/Ov002_AddToHand.c','Ov002_AddToHand').replace('Ov002_AddToHand','eur_add')
eur=eur.replace('Ov002_AddToExtraDeck(arg1->flag13, (int)arg1);','return extra(arg1->flag13,arg1);')
eur=eur.replace('Ov002_CopyCardWord(dst, (const int *)arg1);','memcpy(dst,arg1,4);')
test=Path(__file__).with_name('review_hand_append.inc').read_text()
pair('hand_write','',test.replace('/* EUR */',eur),[])
