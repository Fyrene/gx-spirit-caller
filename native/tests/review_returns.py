"""Audit R0 at the return boundary, never infer it from the host body."""
from hashlib import sha256
import re
import struct
import sys
from pathlib import Path

# Digests bind the reviewed control-flow paths (including literal pools).
CASES = {
    'Ov002_AiUsesThunderDragon': (0x22961a0,28,'c5a214173778ce50a0edc952f8e18b737a06ef7b79f972092c5793c6ac1e846d'),
    'Ov002_FitsSlotAWingbeatOfGiantDragon': (0x21eeea4,32,'ea29e304dd344f7e5be5ad8331cb8cd9a442f703ea4e1902fb4cf72cab8c779d'),
    'Ov002_StartStrikeNinja': (0x21f8560,100,'7c67a2bb8c4110a6b235b69e92a642977e85bc37cbc9e2dc3d95c84ff2269d1c'),
    'func_ov002_02242ea8': (0x2242ea8,128,'6a95eb1de2c92349c85ed0b3749b5528e062ca1aa70c7d3205a1bf837ae85247'),
}

def require(ok):
    if not ok:
        raise ValueError('unverified EUR return path')

def prove(rom,addresses):
    sys.path.insert(0,str(Path(__file__).resolve().parents[1]))
    from overlay_data import overlay
    base,data=overlay(rom,2)
    def unique(fn,addr):
        require(addresses.get(('overlay002',fn))==[f'0x{addr:08x}'])
    for name,(start,size,digest) in CASES.items():
        unique(name,start)
        code=data[start-base:start-base+size]
        require(sha256(code).hexdigest()==digest)
        w=struct.unpack('<%dI'%(size//4),code)
        def final_call(i,target,pop):
            require(w[i]>>24==0xeb and w[i+1]==pop and not pop&1)
            offset=(w[i]&0xffffff)^0x800000
            unique(target,start+4*i+8+4*(offset-0x800000))
        if start==0x22961a0:
            # LDR ip,[pc,#8] then BX ip. Arguments remain in R0/R1.
            require(w[2]==0xe59fc008 and w[5]==0xe12fff1c)
            unique('Ov002_CountInDeck',w[6])
        elif start==0x21eeea4:
            require(w[3]==0x0a000001)
            final_call(4,'func_ov002_021eb704',0xe8bd8008)
            final_call(6,'func_ov002_021ec82c',0xe8bd8008)
        elif start==0x21f8560:
            require(w[6]==0x1a00000b)  # step != 0 rejoins before common call
            final_call(21,'func_ov002_021fab74',0xe8bd8038)
        else:
            require(w[-4:-1]==(0xe3a00001,0xe1c700b8,0xe8bd83f8))

def rewrite(name,body,legacy,src):
    if name not in CASES:
        return body,'original'
    require(len(re.findall(r'(?m)^void '+name+r'\(',legacy))==1)
    require(len(re.findall(r'(?m)^int '+name+r'\(',src))==1)
    require('return' not in body)
    if name=='func_ov002_02242ea8':
        require(body.rstrip().endswith('self->f8 = 1;\n}'))
        return body.rstrip()[:-1]+'    return self->f8;\n}', 'r0-store'
    calls={
        'Ov002_AiUsesThunderDragon':['Ov002_CountInDeck'],
        'Ov002_FitsSlotAWingbeatOfGiantDragon':['func_ov002_021eb704','func_ov002_021ec82c'],
        'Ov002_StartStrikeNinja':['func_ov002_021fab74']
    }
    for target in calls[name]:
        require(body.count(target)==1 and 'extern int '+target+'(' in legacy)
        body,n=re.subn(r'(?m)^( +)('+target+r'\([^;]+\);)$',r'\1return \2',body)
        require(n==1)
    return body,'r0-call'


if __name__=='__main__':
    from review_objects import addresses
    rom=Path(sys.argv[1]).read_bytes()
    refs=addresses()
    prove(rom,refs)
    def reject(fn,*args):
        try:
            fn(*args)
        except ValueError:
            return
        raise AssertionError('unexpected return proof')
    for target in [*CASES,'Ov002_CountInDeck','func_ov002_021eb704',
                   'func_ov002_021ec82c','func_ov002_021fab74']:
        key=('overlay002',target)
        reject(prove,rom,{**refs,key:refs[key]*2})
        reject(prove,rom,{**refs,key:['0x00000000']})
    for target in CASES:
        decl='void '+target+'('
        native='int '+target+'('
        reject(rewrite,target,'{ return 1; }',decl,native)
        reject(rewrite,target,'{ }',decl,native)
        reject(rewrite,target,'{ }',decl,decl)
    print('EUR R0, four paths and 28 negative contract checks')
