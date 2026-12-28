"""Verify the EUR lookup contract against the private ROM, then run both archives."""
from pathlib import Path
import os
import shlex
import struct
import subprocess as sp
import sys
import tempfile

root=Path(__file__).resolve().parents[1]
sys.path.insert(0,str(root))
from overlay_data import overlay

rom=Path(sys.argv[1]).resolve()
base,data=overlay(rom.read_bytes(),2)

def word(addr):
    assert base<=addr<=base+len(data)-4
    return struct.unpack_from('<I',data,addr-base)[0]

def literal(addr,reg):
    ins=word(addr)
    assert ins >> 12 == 0xe59f0+reg
    return word(addr+8+(ins & 4095))

# LDRHEQ r0,[r2] on match, LDR r0,=0x0000ffff on failure.
assert word(0x021b3998)==0xe350000d and word(0x021b399c)==0x01d200b0
assert literal(0x021b39ac,0)==65535
for call in (0x021e03a4,0x021fffcc,0x0220db38):
    assert word(call)==0xeb000000 | (((0x021b3958-call-8)//4)&0xffffff)
    assert literal(call+4,1)==65535 and word(call+8)==0xe1500001
assert word(0x021fffd8)==0x13a00000 and word(0x0220db44)==0x03a00000
print('EUR kind 13, LDRH, 0x0000ffff and all three call sites verified',flush=True)
for key in ('021fffa8','0220db18'):
    unit='func_ov002_'+key+'.c'
    original=(root.parent/'src/overlay002'/unit).read_text()
    native=(root/'pc/activate'/unit).read_text()
    assert original[original.index('int func_ov002_'+key+'('):].strip() in native

with tempfile.TemporaryDirectory(dir=root/'build') as temp:
    for target,cc in [('host',os.getenv('CC','cc')),('win64',os.environ['WINCC'])]:
        win=target=='win64'
        exe=Path(temp)/('pair.exe' if win else 'pair')
        args=shlex.split(cc)+['-std=c11','-DGX_DIRECT','-O2','-Wall','-Wextra','-Werror',
            '-fno-strict-aliasing','-I.','-Ipc','-I../include','-I../libs/nitro/include',
            'tests/review_slot_pair.c','build/direct/'+target+'/libgxpc.a','-lm','-o',exe]
        sp.run(args,cwd=root,check=True)
        sp.run((['wine'] if win else [])+[exe,('Z:' if win else '')+str(rom)],cwd=root/'build/solo',check=True)
