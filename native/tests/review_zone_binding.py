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

units=['zone_context','zone_actions']
def get(k):
    n='func_ov002_'+k
    return body('../src/overlay002/'+n+'.c',n)
eur=get('02259058')+get('02259124')+get('02259420')
eur=eur.replace('02259124(int a','02259124(ReactionCard *a').replace('(int)(data_ov002_022ce588','(ReactionCard *)(data_ov002_022ce588')
eur=eur.replace('func_ov002_02259420','original').replace('data_ov002_022d016c.callback(*(int *)(data_ov002_022ce288+0x48c),','fit(expected_owner,')
eur=eur.replace('data_ov002_022d016c.callback','enabled').replace('return enabled(a,b,c)','return filter(a,b,c)')
eur=eur.replace('*(int *)((char *)data_ov002_022d016c + 0xd6c)','duel.selectionPlayer')
for a,b in [('active','selectionActive'),('mode','selectionKind'),('error','unk1d80')]:
    eur=eur.replace('data_ov002_022d016c.'+a,'duel.'+b)
eur=eur.replace('data_ov002_022cf178','((char*)&duel+12)').replace('data_ov002_022cf16c','((char*)&duel)')
eur=eur.replace('data_ov002_022ce588','((char*)&events+0x300)').replace('data_ov002_022ce288','((char*)&events)')
a=Path('pc/activation.c').read_text()
owner=a[a.index('PcTrigger *pc_swap_list_owner'):a.index('/* Ov002_CanActivateEffect')]
src=Path(__file__).with_suffix('.inc').read_text()
pair(src.replace('/* ORIGINAL */',owner+eur),[])

# Compare native function identities with the EUR symbols and relocated
# function literals. No call to the held filter or its selector.
import re,struct,sys
def linked(rom):
    sys.path.insert(0,str(Path.cwd()))
    from overlay_data import overlay
    base,data=overlay(Path(rom).read_bytes(),2)
    # Mode 5 computes base + 24*(depth-1), including the primary tail.
    assert struct.unpack_from('<9I',data,0x2259628-base)==(
        0xe59f0138,0xe59f2138,0xe5901484,0xe3a00018,0xe2411001,0xe0202091,
        0xe1a01005,0xe1a02004,0xebfffeb5)
    assert struct.unpack_from('<2I',data,0x2259768-base)==(0x22ce288,0x22ce588)
    # Modes 7/9 skip unavailable hand indices. Modes 8/10 test the
    # signed slot sum before loading the owner and calling the filter.
    assert struct.unpack_from('<7I',data,0x22596ec-base)==(
        0xe1530000,0x23a00000,0x28bd8070,0xe1a00005,0xe1a01004,0xe1a02003,0xe12fff36)
    assert struct.unpack_from('<10I',data,0x225970c-base)==(
        0xe59ccd84,0xe35c0000,0x0a00000c,0xe0842003,0xe352000a,0xca000009,
        0xe59f003c,0xe1a01005,0xe590048c,0xe12fff3c)
    root=Path('../config/eur/arm9/overlays/ov002')
    symbols={int(a,16):n for n,a in re.findall(r'^(\w+) kind:function.*?addr:(0x[0-9a-f]+)',
                                               (root/'symbols.txt').read_text(),re.M)}
    refs=set()
    for pos,dst in re.findall(r'from:(0x\w+) kind:load to:(0x\w+) module:overlay\(2\)',(root/'relocs.txt').read_text()):
        if struct.unpack_from('<I',data,int(pos,16)-base)[0]==int(dst,16):
            refs.add(int(dst,16))
    decl=set()
    calls=[]
    def register(addr,kind,name):
        if addr==0x021f82b8:return
        assert addr in refs and symbols[addr]==name.removeprefix('fit_'),(hex(addr),name)
        if kind:
            decl.add(f'extern int {name}(int,int,int);')
            calls.append(f'check_target({kind},{addr},{name});')
        else:
            decl.add(f'extern PcFit {name};')
            calls.append(f'check_slot({addr},{name});')
    for unit,default in [('links/slot_selection',0),('request/filters',7),('target_filter',7)]:
        src=Path('pc/'+unit+'.c').read_text()
        for addr,kind,name in re.findall(r'\{(0x[0-9a-f]+), *(?:([79]), )?(\w+)\}',src):
            register(int(addr,16),int(kind or default),name)
    for k in (7,9):register(0x0225b2e8,k,'Ov002_FilterAttackTarget')
    register(0x0225bcf4,7,'Ov002_FilterAttackTribute')
    assert len(set(calls))==len(calls)==77
    src=Path(__file__).with_name('review_zone_link.inc').read_text()
    pair(src.replace('/* DECLARATIONS */','\n'.join(sorted(decl))).replace('/* CHECKS */','\n'.join(calls)),[])
if len(sys.argv)>1:linked(sys.argv[1])
