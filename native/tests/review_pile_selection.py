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
from overlay_data import overlay, backwards
rom=Path(sys.argv[1]).read_bytes()
base,data=overlay(rom,2)

def words(addr,n):
    return struct.unpack_from(f'<{n}I',data,addr-base)

# Pin the register path, including the two clears and the key lookup.
relocs=Path('../config/eur/arm9/overlays/ov002/relocs.txt').read_text().splitlines()
for dest,refs in [(0x2253390,[0x22cb968]),(0x22cad38,[0x22536e4,0x2253744])]:
    assert [int(r[5:15],16) for r in relocs if f'to:0x{dest:08x} ' in r]==refs
assert words(0x21af9d0,20)==(
    0xe92d40f8,0xe59fc104,0xe1a07000,0xe1a06001,0xe58c7000,0xe59f00f8,
    0xe58c6004,0xe3a0e000,0xe3a01c02,0xe1a05002,0xe1a04003,0xe58ce008,
    0xeb03b4d5,0xe59f00dc,0xe3a01c01,0xeb03b4d2,0xe1a00007,0xe1a01005,
    0xe1a02004,0xeb028f1a)
assert words(0x229cd5c,5)==(0xe59fc008,0xe1a02001,0xe3a01000,0xe12fff1c,0x20945f4)
off,_,start,size=struct.unpack_from('<4I',rom,32)
arm=backwards(rom[off:off+size],size+struct.unpack_from('<I',rom,off+size-4)[0])
fill=struct.unpack_from('<37I',arm,0x20945f4-start)
lookup=words(0x2253638,19)
assert fill[-1]==0xe12fff1e and lookup[-1]==0xe8bd8008
# Neither leaf uses r7 as a destination or writeback base.
for op in fill+lookup:
    if (op>>25)&7 != 5:
        assert (op>>12)&15 != 7 and (op>>16)&15 != 7
assert words(0x225368c,18)==(
    0xe92d4070,0xe1a05001,0xe1a01805,0xe1a06000,0xe1a00821,0xe1a04002,
    0xebffffe3,0xe1b02000,0xe59f002c,0xe3a01000,0xe580100c,0x4a000005,
    0xe59f1020,0xe1a00006,0xe7913182,0xe1a01005,0xe1a02004,0xe12fff33)
assert words(0x22536e8,17)==(
    0xe92d40f8,0xe1a06001,0xe1a01806,0xe1a07000,0xe1a00821,0xe1a05002,
    0xebffffcc,0xe59f1034,0xe1b02000,0xe591400c,0x4a000005,0xe59f1028,
    0xe1a00007,0xe7913182,0xe1a01006,0xe1a02005,0xe12fff33)
assert words(0x2253390,7)==(
    0xe92d40f8,0xe1a04002,0xe244100c,0xe1a05000,0xe3510003,0x908ff101,0xea00001a)
assert words(0x2253418,11)==(
    0xe3a06000,0xe3570000,0xd8bd80f8,0xe1a00005,0xe1a01004,0xe1a02006,
    0xeb000008,0xe2866001,0xe1560007,0xbafffff8,0xe8bd80f8)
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
opening=Path('pc/open_list.c').read_text()
opening=opening[opening.index('void Ov002_OpenCardList('):]
pair(src.replace('/* SOURCES */',sel+eur+pc+opening),['-I../src/overlay002'])
