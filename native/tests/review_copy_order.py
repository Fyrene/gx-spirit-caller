"""Run from native with the EUR image, GNU ARM binutils and WINCC."""
from pathlib import Path
import tempfile, sys, struct, subprocess as sp, os, shlex
sys.path.insert(0,str(Path.cwd()))
from overlay_data import backwards, overlay

rom=Path(sys.argv[1]).read_bytes()
base,ov=overlay(rom,2)
assert struct.unpack_from('<6I',ov,0x0229cd70-base)==(
    0xe59fc00c,0xe1a03000,0xe1a00001,0xe1a01003,0xe12fff1c,0x02094688)
s,_,base,n=struct.unpack_from('<4I',rom,32)
arm=backwards(rom[s:s+n],n+struct.unpack_from('<I',rom,s+n-4)[0])
with tempfile.TemporaryDirectory() as tmp:
    assembly=Path('../src/main/func_02094688.s').read_text()
    src='\n'.join(line.split(';')[0] for line in assembly.splitlines())+'\n'
    sp.run(['arm-none-eabi-as','-o','copy.o','-'],cwd=tmp,input=src,text=True,check=True)
    sp.run(['arm-none-eabi-objcopy','-j','.text','-O','binary','copy.o','copy.bin'],cwd=tmp,check=True)
    assert (Path(tmp)/'copy.bin').read_bytes()==arm[0x02094688-base:0x020947b8-base]
    for target,compiler in [('host','cc'),('win64',os.environ['WINCC'])]:
        cc=shlex.split(compiler)+'-DGX_DIRECT -std=c11 -O2 -Wall -Wextra -Werror -fno-strict-aliasing -I. -Ipc -I../include -I../libs/nitro/include'.split()
        exe=Path(tmp)/(target+'.exe')
        sp.run(cc+['pc/queue_copy.c','-x','c',Path(__file__).with_suffix('.inc'),'-o',exe],check=True)
        sp.run((['wine'] if target=='win64' else [])+[exe],check=True)
