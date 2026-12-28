"""Match the guarded switch domain against independent EUR pointer rows."""
import re
import sys
import struct
from pathlib import Path
sys.path.insert(0,str(Path(__file__).resolve().parents[1]))
from overlay_data import overlay

base,data=overlay(Path(sys.argv[1]).read_bytes(),2)
rows=[struct.unpack_from('<II',data,0x022cad34-base+i*8) for i in range(391)]
assert all(a[0]<b[0] for a,b in zip(rows,rows[1:]))
for address in (0x02249090,0x0224a3d0,0x0224b49c,0x0224c69c,0x0224e8fc):
    unit=f'func_ov002_{address:08x}.c'
    original=Path('../src/overlay002',unit).read_text()
    native=Path('pc/lists',unit).read_text()
    cases={int(x,0) for x in re.findall(r'case (0x[0-9a-f]+):',original)}
    keys={k for k,p in rows if p==address}
    assert keys and keys==cases,(unit,keys,cases)
    guard='    default: abort(); /* outside the EUR dispatch domain */'
    assert native.count(guard)==1
    clean=native.replace(guard,'').replace('#include <stdlib.h>','').replace('    (void)unused2;','')
    assert [s for s in clean.splitlines() if s.strip()]==[s for s in original.splitlines() if s.strip()]
    print(unit,len(keys),'keys')
assert rows[-1]==(65535,0x02253390)

# Compare every reference to these choice callbacks, including references
# outside the four known tables. Neither a shared row nor a new caller may
# silently expand the default-guard domain.
relocs=Path('../config/eur/arm9/overlays/ov002/relocs.txt').read_text()
catalog=Path('pc/effects/catalog.c').read_text()
for address in (0x0223fdb4,0x0224215c):
    name=f'func_ov002_{address:08x}'
    original=Path('../src/overlay002',name+'.c').read_text()
    keys=sorted(int(x,16) for x in re.findall(r'case (0x[0-9a-f]{4}):',original))
    refs=[line for line in relocs.splitlines() if f'to:0x{address:08x} ' in line]
    assert all(f'kind:load to:0x{address:08x} module:overlay(2)' in line for line in refs)
    actual=[]
    for line in refs:
        pointer=int(line.split()[0].split(':')[1],16)
        assert struct.unpack_from('<I',data,pointer-base)[0]==address
        actual.append((pointer,struct.unpack_from('<I',data,pointer-base-20)[0]))
    expected=[]
    for start,length in [(0x022be1ac,192),(0x022bf3c4,223),(0x022c08c4,476),(0x022c357c,811)]:
        table=catalog.split(f'data_ov002_{start:08x}[] = {{',1)[1].split('};',1)[0]
        lines=[l for l in table.splitlines() if l.strip().startswith('{')]
        assert len(lines)>=length
        for index,line in enumerate(lines):
            ptr=start+24*index+20
            if 'Choose_'+name in line:
                expected.append((ptr,int(line.split(',')[0].split('{')[1],16)))
            if index<length:
                assert (struct.unpack_from('<I',data,ptr-base)[0]==address)==('Choose_'+name in line)
    assert sorted(expected)==sorted(actual) and keys==sorted(key for ptr,key in actual)
    print(name,len(keys),'EUR choices and relocations')

# The reconstructed void declaration loses r0. Check the header read, literal,
# routing and all three BL targets including their immediate returns.
start=0x021efd38
code=struct.unpack_from('<16I',data,start-base)
assert code[:9]==(0xe92d4008,0xe1d0c0ba,0xe59f302c,0xe15c0003,0x0a000003,
                  0xe2833003,0xe15c0003,0x0a000002,0xea000003)
assert code[15]==0x1706
for i,target in ((9,0x021e99a4),(11,0x021eb964),(13,0x021ea390)):
    assert code[i]>>24==0xeb and code[i+1]==0xe8bd8008
    displacement=((code[i]&0xffffff)^0x800000)-0x800000
    assert start+i*4+8+4*displacement==target
print("021efd38 EUR header and three preserved filter returns")

# Compare the two columns before host pointer widening. The row with no
# filename is the phase toggle. Its draw/upload branches are both skipped.
def string_at(pointer):
    pos=pointer-base
    assert 0<=pos<len(data)
    return data[pos:data.index(0,pos)].decode('ascii')

assert string_at(0x022cbb58)=='/duel2d/dlg_btn%s.LZ5bg'
buttons=Path("tests/review_providers.c").read_text().split("static int button_cases(void)",1)[1]
suffixes=re.findall(r'"([^"]+)"|(NULL)',buttons.split("};",1)[0])
assert len(suffixes)==18
for i,(suffix,null) in enumerate(suffixes):
    pointer,palette=struct.unpack_from('<II',data,0x022ca3d8-base+i*8)
    assert palette==(5 if i==9 else 3)
    assert (pointer==0)==bool(null)==(i==15)
    if pointer:
        assert string_at(pointer)==suffix
        assert len(string_at(0x022cbb58)%suffix)<32
print("18 EUR button suffix and palette rows")

strip=Path("tests/review_sort.inc").read_text().split("static int strip_assets(void)",1)[1]
rows=re.findall(r'\{"(\w+)",(0x[0-9a-f]+)\}',strip.split("};",1)[0])
assert len(rows)==14
for i,(name,offset) in enumerate(rows):
    address,tile=struct.unpack_from('<II',data,0x022cc658-base+8*i)
    assert string_at(address)==f'/duel2d/{name}.LZ5bg' and tile==int(offset,16)
print("14 EUR card strip paths and tile offsets")

# Handler identity comparison in 02257db4 is not an eighth dispatch.
starts=[struct.unpack_from('<6I',data,0x022c08c4-base+24*i) for i in range(476)]
assert [r[0] for r in starts if r[4]==0x021f781c]==[0x1388,0x1532,0x161e,0x1656,0x1685,0x1686,0x1a80]
for addr,insn in [(0x022a1100,0xe24ddf42),(0x022a1540,0xe28d0008),
                  (0x022a154c,0xe28d0088),(0x022a1550,0xe28d2008),(0x022a1564,0xe28d0088)]:
    assert struct.unpack_from('<I',data,addr-base)[0]==insn
from prepare import read_file
rom=Path(sys.argv[1]).read_bytes()
idx=read_file(rom,'bin/DLG_Indx_I.bin',ignore_case=True)
body=read_file(rom,'bin/DLG_Text_I.bin',ignore_case=True)
off=struct.unpack_from('<I',idx,4*0x1b1)[0]
it=body[off:body.index(0,off)]
assert len(it)==142 and len(re.sub(rb'@[0-9]',b'',it))==134
print("7 mode-1 rows, 128-byte ARM buffer spacing and 142/134 Italian bytes")

# 02257464 uses mode 0 also for mode 2 with kind 0x23.
for address,count in [(0x022c357c,812),(0x022c08c4,477),(0x022be1ac,193),(0x022bf3c4,224)]:
    rows=[struct.unpack_from('<6I',data,address-base+24*i) for i in range(count)]
    meteor=[r for r in rows if r[0]==0x1460]
    assert meteor==([(0x1460,0x02210104,0,0x02203738,0,0)] if address==0x022c357c else [])
print("Meteor activation address and three negative EUR tables")

for src,target in [(0x0226be18,0x0226bad0),(0x0226be20,0x0226baf8),(0x0226be24,0x0226bb58)]:
    assert struct.unpack_from('<I',data,src-base)[0]==target
print("3 hand request filter literals")

# Magical Hats 02288aa0. Player stride, count, hand base, 13-bit ID,
# increment and unsigned loop bound. The deck is a separate list gate.
for a,v in [(0x2289a34,0x868),(0x2289a5c,0x22cf16c),(0x2289a78,0x22cf178),
            (0x2289988,0xe59f10e8),(0x2289998,0xe0030092),(0x228999c,0xe7911003),
            (0x22899b0,0xe59f00a4),(0x22899b8,0xe0800003),(0x22899c4,0xe2800e12),
            (0x22899dc,0xe590c000),(0x22899e0,0xe1a0c98c),(0x22899e8,0xe1a0c9ac),
            (0x2289a94,0xe2822001),(0x2289a98,0xe1520001),(0x2289a9c,0xe2800004),
            (0x2289aa0,0x3affffcd)]:
    assert struct.unpack_from('<I',data,a-base)[0]==v
print("Magical Hats EUR hand scan and unsigned loop")

for src,target in [(0x0226c2b4,0x0226be44),(0x02275ea8,0x02275ab4)]:
    assert struct.unpack_from('<I',data,src-base)[0]==target
branch=struct.unpack_from('<I',data,0x02275e4c-base)[0]
assert branch==0xeb000000 | (((0x021ded1c-0x02275e54)//4)&0xffffff)
assert struct.unpack_from('<5I',data,0x021ded1c-base)==(
    0xe59fc008,0xe3a0200e,0xe3a03000,0xe12fff1c,0x021de134)
print("Two request filters and direct grave wrapper arguments 14,0")

# Kind 10 enters through 0226b034. Nine effects pass the trigger ID,
# attack targeting passes 139c at four sites. Creature Swap calls twice.
routes={0x02215bf4:0x12dc,0x0221dda4:0x142a,0x02223244:0x1516,
        0x02223714:0x151a,0x0222483c:0x1544,0x022274d8:0x15f3,
        0x0222b3a4:0x16df,0x02231b88:0x18b5,0x02234e20:0x198e}
seen=[]
for address,count in [(0x022c357c,812),(0x022c08c4,477),(0x022be1ac,193),(0x022bf3c4,224)]:
    for i in range(count):
        card,fn=struct.unpack_from('<II',data,address-base+24*i)
        if fn in routes:
            assert routes[fn]==card
            seen.append(fn)
assert sorted(seen)==sorted(routes)
ov=Path('../config/eur/arm9/overlays/ov002')
calls=[int(x,16) for x in re.findall(r'from:0x(\w+) kind:arm_call to:0x0226b034 ',(ov/'relocs.txt').read_text())]
assert len(calls)==14
owners=[]
for sz,a in re.findall(r'kind:function\(arm,size=0x(\w+)\) addr:0x(\w+)',(ov/'symbols.txt').read_text()):
    start=int(a,16)
    owners.extend(start for pc in calls if start<=pc<start+int(sz,16))
assert sorted(owners)==sorted([*routes,0x0221dda4]+[0x0225b338]*4)
for pc in calls:
    assert struct.unpack_from('<I',data,pc-base)[0]==0xeb000000 | (((0x0226b034-pc-8)//4)&0xffffff)
attack=Path('../src/overlay002/Ov002_ChooseAttackTarget.c').read_text()
assert attack.count('func_ov002_0226b034(other,0x139c,G.card)')==4
for pc,target in [(0x0226c570,0x0226c2b8),(0x0226cbe4,0x0226c584),(0x0226cbf0,0x0226c930),
                  (0x0226cbf4,0x0226c5f4),(0x0226cbf8,0x0226c7cc),(0x0226cbfc,0x0226c6a8),
                  (0x0226cc00,0x0226c884),(0x0226cc04,0x0226c708)]:
    assert struct.unpack_from('<I',data,pc-base)[0]==target
print("14 EUR kind-10 calls, nine effect rows and eight kind-9/10 filter literals")
