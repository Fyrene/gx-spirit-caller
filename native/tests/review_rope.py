"""Run from native with WINCC."""
from pathlib import Path
import sys, os, shlex, subprocess as sp, tempfile

def body(path, name):
    s=Path(path).read_text()
    i=s.index('int '+name+'(')
    return s[i:s.index('\n}',i)+2]+'\n'

def pair(source, flags, extra=(), rom=None):
    with tempfile.TemporaryDirectory() as tmp:
        test=Path(tmp)/'pair.c'
        test.write_text(source)
        for target,compiler in [('host','cc'),('win64',os.environ['WINCC'])]:
            cc=shlex.split(compiler)+flags+'-DGX_DIRECT -std=c11 -O2 -Wall -Wextra -Werror -fno-strict-aliasing -I. -Ipc -I../include -I../libs/nitro/include'.split()
            for unit in units: sp.run(cc+["-c","pc/"+unit+".c","-o",Path(tmp)/"unit.o"],check=True)
            exe=Path(tmp)/(target+'.exe')
            sp.run(cc+list(extra)+[test,f'build/direct/{target}/libgxpc.a','-lm','-o',exe],check=True)
            win=target=='win64'
            args=[('Z:' if win else '')+rom] if rom else []
            sp.run((['wine'] if win else [])+[exe]+args,cwd='build/solo' if rom else None,check=True)

units=['resolve/Ov002_StartRopeOfLife','resolve/Ov002_ResolveRopeOfLife']
eur=body('../src/overlay002/Ov002_StartRopeOfLife.c','Ov002_StartRopeOfLife')
eur=eur.replace('Ov002_StartRopeOfLife','original').replace('struct Obj','struct Wide').replace('(void *)side','side')
layout=Path('../src/overlay002/Ov002_StartRopeOfLife.c').read_text()
wide=layout[layout.index('struct Obj'):layout.index('struct State')].replace('Obj','Wide').replace('[1]','[32]')
wide+=layout[layout.index('struct Packed'):layout.index('extern struct State')]
eur=eur.replace('data_ov002_022ce288.step','data_ov002_022ce288.first_result')
eur=eur.replace('data_ov002_022cf178 + (side & 1) * 0x868','&data_ov002_022cf16c.players[side].handCount')
defined=sys.argv[1:]==['--defined-only']
listing=Path('../src/overlay002/Ov002_ListCardsForRopeOfLife.c').read_text()
listing=listing.replace('data_ov002_022ce288','queue').replace('data_ov002_022ce884','events').replace('data_ov002_022cf16c','players')
listing=listing.replace('int unused2) {','int unused2) { (void)unused1; (void)unused2;')
src=Path(__file__).with_suffix('.inc').read_text()
pair(src.replace('/* ORIGINAL */',wide+eur+listing),['-DDEFINED_ONLY'] if defined else [])

# Isolate only the hand departure in the start routine. Keep other
# users of the hand helpers in the archive bound to their real symbols.
battle=Path(__file__).with_name('review_rope_source.inc').read_text()
flags=['-DOv002_StartRopeOfLife=test_start',
       '-Dpc_call_Ov002_StartRopeOfLife=pc_call_test_start',
       '-Dfunc_ov002_021d7a1c=test_discard']
unit=['pc/resolve/Ov002_StartRopeOfLife.c']
pair(battle,flags,unit)

if defined: sys.exit(0)
if len(sys.argv)>1:
    pair(battle,flags+['-DREPEATED_BATTLES'],unit,str(Path(sys.argv[1]).resolve()))

    # Check the step table and each relocated caller against the EUR image.
    import struct
    sys.path.insert(0,str(Path.cwd()))
    from overlay_data import overlay
    from prepare import read_file
    rom=Path(sys.argv[1]).read_bytes()
    base,data=overlay(rom,2)
    indices=struct.unpack('<3040H',read_file(rom,'bin/CARD_IntID.bin'))
    cards=[a&8191 for a,_ in struct.iter_unpack('<II',read_file(rom,'bin/CARD_Prop.bin'))]
    assert len(cards)==len(set(cards))==1460 and cards[0]==0
    assert {4000+i for i,x in enumerate(indices) if x}==set(cards[1:])
    assert all(indices[x-4000]==i for i,x in enumerate(cards) if i)
    assert not set(cards).intersection((0x1aac,0x1b2c))
    decks=read_file(rom,'deck',listing=True)
    total=0
    for name in decks:
        assert name.endswith('.ydc')
        raw=read_file(rom,'deck/'+name)
        pos=8
        for limit in (80,31,15):
            count,=struct.unpack_from('<H',raw,pos)
            assert count<=limit
            pos+=2
            for card in struct.unpack_from(f'<{count}H',raw,pos):
                assert 4000<=card<7040 and indices[card-4000]
            total+=count
            pos+=2*count
        assert pos==len(raw)
    assert (len(decks),total)==(143,6037)
    def word(addr):
        return struct.unpack_from('<I',data,addr-base)[0]
    reloc=Path('../config/eur/arm9/overlays/ov002/relocs.txt').read_text().splitlines()
    def callers(target):
        return [int(line[5:15],16) for line in reloc if f'to:0x{target:08x} ' in line]
    # Sole start and list rows. The selection mask uses the same ID.
    assert callers(0x21f71a0)==[0x22c5224] and word(0x22c5214)==0x14a7
    assert callers(0x224ac6c)==[0x22cafb0] and word(0x22cafac)==0x14a7
    assert word(0x22c5224)==0x21f71a0 and word(0x22cafb0)==0x224ac6c
    # The local tick returns before phase dispatch on a busy event.
    assert callers(0x21e73a4)==[0x21b09c8] and callers(0x21b08a8)==[0x21b0a14]
    assert struct.unpack_from('<4I',data,0x21b09dc-base)==(
        0xe3500000,0xe5812d14,0x13a00000,0x18bd8010)
    assert [word(a) for a in (0x21e73ac,0x21e73c0,0x21e73e8,0x21e73fc)]==[
        0xe5901598,0xe59005a0,0xe5901490,0xe5900688]
    assert word(0x21dee5c)==0xe3a00016 and 0x21dee60 in callers(0x2244fe4)
    assert callers(0x225ee48)==[0x22cb994]
    assert word(0x2262800)==0x22cb96c and word(0x22cb994)==0x225ee48
    assert word(0x22cb998)==0x2260ce0
    for target,sites in [(0x21ded8c,[0x225faf8,0x22609a4]),
                         (0x22627ac,[0x22628b8,0x22660d8,0x22665c4,0x2299c28])]:
        assert callers(target)==sites
        for site in sites:
            ins=word(site)
            assert ins>>24==0xeb and ((site+8+4*ins-target)&0x3ffffff)==0
    # Grave actions use mode 2, tag 0. The EUR table has no 1aac
    # handler here, even though the grave action table contains it.
    for i,card in [(12,0x1aac),(14,0x1b2c)]:
        row=0x22c819c+16*i
        assert [word(row+k) for k in range(0,16,4)]==[card,14,0x2259914,0x2259a68]
    blocked=[word(0x22c819c+16*i) for i in range(27)
             if word(0x22c819c+16*i) in (0x1aac,0x1b2c)]
    assert blocked==[0x1aac,0x1b2c]
    rows=[0x22be1ac+24*i for i in range(0xc1)]
    ids=[word(row) for row in rows]
    assert ids==sorted(ids) and 0x1aac not in ids
    assert word(rows[ids.index(0x1b2c)]+12)==0x220e3c8
    flow=Path(__file__).with_name('review_rope_flow.inc').read_text()
    # Direct kind-seven requests in the start and choice regions.
    def sites(target):
        return [a for a in callers(target) if 0x21f49d0<=a<0x2200000 or 0x223de04<=a<0x2244fc4]
    assert sites(0x22592ec)==[0x21f86b0,0x21f8c38,0x21f8d78,0x21f9050,
                             0x21f9740,0x21fb544,0x21fb90c]
    assert not sites(0x2259324) and not sites(0x22592b8)
    assert sites(0x2259774)==[0x21f73d4]
    states={0x21f862c:10,0x21f8b00:2,0x21f8d10:0,0x21f8fc0:0,
            0x21f96d8:0,0x21fb488:1,0x21fb714:2}
    expected=[]
    indirect={start:[] for start in (0x21f4a00,0x21f8530,0x21f8490)}
    tributes=[]
    for table,n,mode in [(0x22be1ac,193,2),(0x22bf3c4,224,3),
                         (0x22c08c4,477,1),(0x22c357c,812,0)]:
        for i in range(n):
            row=table+24*i
            start=word(row+16)
            if start in (0x21f5180,0x21f6754):
                assert not word(row+20)
                tributes.append((word(row),mode,1 if start==0x21f5180 else 2))
            if start in indirect:
                indirect[start].append((word(row),mode,word(row+20)))
            if start in states:
                expected.append((word(row),mode,states[start]))
    import re
    fixture=flow.split('static const int rows[][3]={')[1].split('};')[0]
    rows=[(int(a,16),int(b),int(c)) for a,b,c in re.findall(r'{(0x[0-9a-f]+),([0-3]),([0-9]+)}',fixture)]
    assert len(rows)==17 and sorted(expected)==sorted(rows),expected
    units.append("state/func_ov002_021b0930")
    pair(flow,[],rom=str(Path(sys.argv[1]).resolve()))
    costs=Path(__file__).with_name('review_rope_costs.inc').read_text()
    fixture=costs.split('static const int costs[][3]={')[1].split('};')[0]
    rows=[(int(a,16),int(b),int(c,16))
          for a,b,c in re.findall(r'{(0x[0-9a-f]+),([0-3]),(0x[0-9a-f]+|0)}',fixture)]
    assert [len(group) for group in indirect.values()]==[39,4,3]
    assert rows==[item for group in indirect.values() for item in group],indirect
    fixture=costs.split('static void tributes(void){')[1].split('};')[0]
    rows=[(int(a,16),int(b),int(c))
          for a,b,c in re.findall(r'{(0x[0-9a-f]+),([0-3]),([12])}',fixture)]
    assert len(rows)==10 and rows==tributes,tributes
    # Keep presentation stubs out of the ordinary battle fixture.
    source=flow.replace('int main(', 'int battle_cases(')+costs
    units.extend(["request/func_ov002_0226b400","request/func_ov002_0226c368"])
    pair(source,[],rom=str(Path(sys.argv[1]).resolve()))
