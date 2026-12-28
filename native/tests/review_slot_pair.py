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
# 021b39c4 returns an explicitly zero-extended pair or the same sentinel.
assert (word(0x021b3a90),word(0x021b3a94))==(0xe1a00807,0xe1a00820)
assert literal(0x021b3aa4,0)==65535
for call in (0x021dc06c,0x021dda5c,0x021e02ac,0x021e792c,0x021e9258,0x02205d90,0x02227158,0x0228b2b0):
    assert word(call)==0xeb000000 | (((0x021b39c4-call-8)//4)&0xffffff)
    if call in (0x021dc06c,0x021dda5c,0x02227158):
        assert (word(call+4),word(call+8))==(0xe1a01800,0xe1a01821)
    else:
        assert literal(call+4,1)==65535 and word(call+8)==0xe1500001
print('EUR Union pair: eight call sites including five sentinel checks',flush=True)
for path in ('activate/func_ov002_021fffa8','activate/func_ov002_0220db18',
             'activate/func_ov002_02205d70','func_ov002_021e7918','replies/Ov002_AiRepliesWithFormationUnion'):
    unit=Path(path+'.c')
    original=(root.parent/'src/overlay002'/unit.name).read_text()
    native=(root/'pc'/unit).read_text()
    assert original[original.index('int '+unit.stem+'('):].strip() in native

for target in ('host','win64'):
    folder=root/'build/direct'/target
    consumers={f.stem for f in folder.rglob('*.d') if 'pc/slot_pair.h' in f.read_text()}
    assert consumers==set('func_ov002_021fffa8 func_ov002_0220db18 Ov002_ApplyBattleDamage '
        'func_ov002_021e7918 func_ov002_021e8fcc func_ov002_02205d70 Ov002_QueueSlotDeparture '
        'Ov002_MarkLeavingSlots Ov002_AiRepliesWithFormationUnion Ov002_ResolveCombinationAttack'.split())
    imports=set()
    for line in sp.check_output(['nm','-A','-u',folder/'libgxpc.a'],text=True).splitlines():
        if line.endswith((' U func_ov002_021b3958',' U func_ov002_021b39c4')):
            imports.add(Path(line.split(':')[-2]).stem)
    assert imports==consumers,imports^consumers

with tempfile.TemporaryDirectory(dir=root/'build') as temp:
    for target,cc in [('host',os.getenv('CC','cc')),('win64',os.environ['WINCC'])]:
        win=target=='win64'
        exe=Path(temp)/('pair.exe' if win else 'pair')
        args=shlex.split(cc)+['-std=c11','-DGX_DIRECT','-O2','-Wall','-Wextra','-Werror',
            '-fno-strict-aliasing','-I.','-Ipc','-I../include','-I../libs/nitro/include',
            'tests/review_slot_pair.c','build/direct/'+target+'/libgxpc.a','-lm','-o',exe]
        sp.run(args,cwd=root,check=True)
        sp.run((['wine'] if win else [])+[exe,('Z:' if win else '')+str(rom)],cwd=root/'build/solo',check=True)
