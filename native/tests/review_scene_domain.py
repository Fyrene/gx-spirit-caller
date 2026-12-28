"""From native with the EUR image, solo pack and WINCC."""
from pathlib import Path
import sys
rom=str(Path(sys.argv[1]).resolve())
prefix=Path('tests/review_missing_member.py').read_text().split('pair(Path(__file__)')[0]
exec(prefix.replace('[exe],check=True)',"[exe,('Z:' if target=='win64' else '')+rom],cwd='build/solo',check=True)"))
import re
# Check the only immediate selection of the incomplete descriptor.
import struct
graph={}
exec(Path('tests/review_dispatch_steps.py').read_text().split('from pathlib import Path')[0],graph)
a,b=graph['a'],graph['b']
owners={}
for i,k,stack,events,r in graph['seen']:
    if k==3:owners.setdefault(r,set()).add(i)
calls={i for z in owners.values() for i in z if a[i]>>24 in (0x42,0x43)}
effects={i for i in calls if a[i+1]==0x020dcfc0}
assert {i for i in effects if a[i]&0xffffff==21}=={3201}
assert [r for r,z in owners.items() if 3201 in z]==[3200]
# Group 12 is effect 10. Check the call inventory against EUR relocations.
rel=Path('../config/eur/arm9/overlays/ov002/relocs.txt').read_text()
assert rel.count('kind:arm_call to:0x022bdb88 ')==29
assert rel.count('to:0x022cd090 ')==1
pattern=r'func_ov002_022bdb88\([^,]+,\s*([^,]+),'
pcalls=[]
for stem in ['board_effects','message/field_effects','message/state_804','message/state_5a4',
             'message/board_update','message/state_428','message/attack']:
    p=Path('pc/'+stem+'.c')
    for line in p.read_text().splitlines():
        if line.startswith('void *func_ov002_022bdb88'):continue
        pcalls.extend(re.findall(pattern,line))
assert len(pcalls)==29
constants={int(v,0) for v in pcalls if v[0].isdigit()}
assert 10 not in constants
assert sorted(v for v in pcalls if not v[0].isdigit())==[
    'effect','effect','id','id','id','msg','s->attackEffect[first]','s->attackEffect[second]']
assert [struct.unpack_from('<h',b,len(b)-430+24*i)[0] for i in range(18)]==list(range(30,48))
# The two shared-variable selectors set slot 24 in the same interpreter turn.
assert {i for i in effects if a[i]&0xffffff==0x10018}=={2802,5605}
assert a[2799:2802]==[0xf518000a,0xf7010018,0x2d]
assert a[5600]==0xf518003d and a[5604]==0xf518003e
assert a[2791:2793]==[0xfb00052d,1] and a[2794]==0xf52d0001
assert a[2795:2797]==[0xfb00092d,6] and a[2798]==0xf52d0006
assert graph['edge'](2793)==2795 and graph['edge'](2797)==2799
# Local 14 is either a constant or one of four bounded sums.
for r,z in owners.items():
    if not z.intersection(effects):continue
    for i in z.intersection(effects):
        assert a[i]>>16&255==0 or a[i]&0xffffff in (0x10018,0x1002e)
    for i in z:
        if a[i]>>16==0xf52e:assert a[i]&65535!=21
        if a[i]>>16==0xf62e:assert i==6852 and a[i]==0xf62e0022
        if a[i]>>24==0xf7 and a[i]&255==46:
            assert i in (5427,5435,6853,8811,8819,9137)
assert [a[i-1]&65535 for i in (5427,5435,8811,8819,9137)]==[56,49,132,127,138]
for start in (5358,8742):
    assert [a[start+9*j] for j in range(5)]==[0xf5220000+j for j in range(5)]
assert a[6853:6856]==[0xf700002e,100,0x4201002e]
assert a[6893:6896]==[0xf622002d,0xf7000522,255]
assert (a[9699],a[9703])==(0xf52c0000,0xf52c0001)
# Resolve each borrowed archive by kind-3 ordinal, independently of parent.
o=199672+12*6940
pairs=set()
for group in range(103):
    _,l=struct.unpack_from('<II',b,o);o+=8
    roots=[]
    for j in range(l):
        addr,k=struct.unpack_from('<II',b,o);o+=8
        if k==3:roots.append(addr//4)
    if 3200 in roots:assert group==12
    for r in roots:
        for i in calls.intersection(owners[r]):
            if a[i]>>24!=0x43 or a[i+2]&65535==65535:continue
            peer=roots[a[i+2]&65535]
            row=a[i]&65535
            if a[i]>>16&255:
                assert i in (5168,8552) and a[i-1]==0xf52e002e
                assert a[i-7]==0xfb000122 and graph['edge'](i-5)==i+10
                assert a[i-4]==0xfb00022d and a[i-3]==5 and a[i+13]==a[i-1]
                row=46
            assert any(a[t]>>24==0x42 and a[t+1]==a[i+1] and
                       (a[t]==0x42000000+row or (row==46 and t==i+14))
                       for t in owners[peer])
            pairs.add((a[i+1],row))
assert pairs=={(0x20dcfc0,i) for i in (2,17,18,19,46,64)}|{(0x20ce1c0,8),(0x20c6f90,0)}
assert 'if (opened == 0) {\n        return 0;' in Path('../src/main/Memory_Init.c').read_text().split('int File_FitsMemory(')[1]
# Preserve the EUR track selection order and bits after the model lookup.
s=body(base+m+'.c',m)
tracks=re.findall(r'if\(in->([a-e])\) \{[^}]*?o->flags\|=(\d+);',s)
assert tracks==[('d','8'),('a','1'),('b','2'),('c','4'),('e','16')]
steps=''.join('if(in->animations[%d]){require_member(in->animations[%d]);o->animation|=%s;}\n'%(ord(c)-97,ord(c)-97,b) for c,b in tracks)
ref=ref.replace('return decode(o->resources[3]);','assert(o->resources[3]);'+steps+'return 1;')
model=body(pc,m).replace(m,'make_child')
pair(Path(__file__).with_suffix('.inc').read_text().replace('/* SOURCE */',ref).replace('/* CHILD */',member+model),[])
