"""Run from native with the EUR image and WINCC."""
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
def show(a,n):
    with tempfile.NamedTemporaryFile() as f:
        f.write(data[a-base:a-base+n]);f.flush()
        return sp.check_output(['arm-none-eabi-objdump','-b','binary','-m','arm','-D','--adjust-vma='+hex(a),f.name],text=True)
def check(words):
    for addr,w in words.items():
        assert struct.unpack_from('<I',data,addr-base)[0]==w
# Caller SP is the first result word. BL writes the next address
# into LR. Each search saves LR in the word below the result.
check({0x228dbe8:0xe24dd008,0x228dc18:0xebf683a4,0x228dc24:0xe28d1000,
       0x228dc2c:0xebf6867b,0x228dc30:0xe28d1000,0x228dc34:0xe2406001,
       0x228dc38:0xe7911106,0x228dc48:0xebfcd7c4,0x228dc54:0xe28d1000,
       0x228dc58:0xe7911106,0x228dc60:0xebfcb18b,0x21c3b60:0xe92d40f8,
       0x21ba294:0xe92d40f8,0x21c3ba4:0xebf9a8f3,0x21ba2d8:0xebf9cf26})
check({0x21c3b74:0xe1a05001,0x21c3b98:0xe1a01005,0x21ba2a8:0xe1a05001,0x21ba2cc:0xe1a01005})
for addr in (0x21c3b60,0x21ba294):
    assert not any('str' in x or 'stm' in x for x in show(addr,0x70).splitlines())
from overlay_data import backwards
rom=Path(sys.argv[1]).read_bytes()
start,_,base,size=struct.unpack_from('<4I',rom,32)
data=backwards(rom[start:start+size],size+struct.unpack_from('<I',rom,start+size-4)[0])
check({0x202df78:0xe1500001,0x202eab0:0xe92d4008,0x202eac4:0xe8bd8008,0x202f620:0xe24dd008,
       0x202f628:0xe3510000,0x202f62c:0x028d1000,0x202f9c8:0xe3a00000})
for addr,n in [(0x202e8ec,0x1c4),(0x202f620,0x3b4)]:
    for line in show(addr,n).splitlines():
        if 'str' in line or 'stm' in line or 'push' in line:
            assert addr==0x202f620 and ('[r1]' in line or '[r1, #4]' in line or 'r1, {' in line)
name='func_ov002_0228dbe4'
units=['state/'+name]
helpers=''.join(body('../src/main/'+n+'.c',n) for n in
                ['Card_GetLvFamily','Card_IsLvMonster','func_0202f620','Card_HasSameName'])
for zone in ['Hand','Deck']:
    fn='Ov002_FindIn'+zone+'ById'
    code=body('../src/overlay002/'+fn+'.c',fn).replace('struct Ov002Slot','Ov002CardWord')
    code=code.replace('data_ov002_022cf178','(bytes+12)').replace('data_ov002_022cf17c','(bytes+16)').replace('data_ov002_022cf16c','bytes')
    helpers+=code
eur=body('../src/overlay002/'+name+'.c',name).replace(name,'eur')
eur=eur.replace('int out[2];','int frame[3]={0x0228dc1c,0,0}; int *out=frame+1;')
eur=eur.replace('Ov002_FindInHandById(player, out[last])','hand(player,out[last],frame)')
src=Path(__file__).with_suffix('.inc').read_text()
pair(src.replace('/* TABLES */',helpers).replace('/* SOURCE */',eur+body('pc/'+units[0]+'.c',name)),[])
