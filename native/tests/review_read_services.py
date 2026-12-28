"""Run from native with the EUR image and WINCC, after building both archives."""
from pathlib import Path
import os, shlex, struct, subprocess as sp, sys, tempfile
sys.path.insert(0,str(Path.cwd()))
from overlay_data import backwards

rom=Path(sys.argv[1]).resolve()
data=rom.read_bytes()
s,_,base,n=struct.unpack_from('<4I',data,32)
arm=backwards(data[s:s+n],n+struct.unpack_from('<I',data,s+n-4)[0])
def word(a):
    return struct.unpack_from('<I',arm,a-base)[0]
def branch(a,target):
    assert word(a)==0xeb000000|(((target-a-8)//4)&0xffffff)
# Main_Init -> OS_Init -> OS_InitThread, then tick, alarm and FS_Init.
for a,target in [(0x20063a8,0x209295c),(0x209298c,0x2091e2c),
                 (0x20063ac,0x20931f8),(0x20063b0,0x209362c),(0x20063fc,0x20983b8)]:
    branch(a,target)
# Check both readers and the stores of 1 in the corresponding initializers.
for call,getter,load,slot,literal in [
        (0x2038ae8,0x2091678,0xe5900000,0x21a63cc,0x2091f4c),
        (0x2038af4,0x20931e8,0xe1d000b0,0x21a66c0,0x209327c),
        (0x2038b00,0x209361c,0xe1d000b0,0x21a66d0,0x209367c)]:
    branch(call,getter)
    assert struct.unpack_from('<4I',arm,getter-base)==(0xe59f0004,load,0xe12fff1e,slot)
    assert word(literal)==slot
for a,value in [(0x2091e34,0xe59f3110),(0x2091e5c,0xe3a06001),(0x2091ebc,0xe5836000),
                (0x2093200,0xe59f1074),(0x2093218,0xe3a02001),(0x2093220,0xe1c120b0),
                (0x2093634,0xe59f1040),(0x209364c,0xe3a00001),(0x2093650,0xe1c100b0)]:
    assert word(a)==value
# The capture getter reads the word cleared by Init and Stop, set by Start.
assert struct.unpack_from('<4I',arm,0x2088d7c-base)==(0xe59f0004,0xe5900000,0xe12fff1e,0x21a524c)
for a,value in [(0x2088d60,0xe3a02000),(0x2088d64,0xe59f000c),(0x2088d6c,0xe5802000),
                (0x208899c,0xe59f4310),(0x2088c0c,0xe3a00001),(0x2088c10,0xe5840000),
                (0x208887c,0xe59f40dc),(0x2088950,0xe3a00000),(0x2088954,0xe5840000)]:
    assert word(a)==value
assert word(0x2088d78)==word(0x2088cb4)==word(0x2088960)==0x21a524c
with tempfile.TemporaryDirectory() as tmp:
    for target,compiler in [('host','cc'),('win64',os.environ['WINCC'])]:
        cc=shlex.split(compiler)+'-DGX_DIRECT -std=c11 -O2 -Wall -Wextra -Werror -fno-strict-aliasing -I. -Ipc -I../include -I../libs/nitro/include'.split()
        exe=Path(tmp)/(target+'.exe')
        sp.run(cc+['-x','c',Path(__file__).with_suffix('.inc'),'-x','none',
                   f'build/direct/{target}/libgxpc.a','-lm','-o',exe],check=True)
        win=target=='win64'
        sp.run((['wine'] if win else [])+[exe,('Z:' if win else '')+str(rom)],cwd='build/solo',check=True)
