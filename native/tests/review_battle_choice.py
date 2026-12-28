"""Run from native with the EUR image and WINCC."""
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

import re,sys,struct
sys.path.insert(0,str(Path.cwd()))
from overlay_data import overlay
base,data=overlay(Path(sys.argv[1]).read_bytes(),2)
# Signed count, conditional return on matching side and ID, 24-byte step.
assert struct.unpack_from('<18I',data,0x228bd00-base)==(
    0xe5934480,0xe3540000,0xda00000e,0xe59f24a4,0xe1d200b0,0xe1a00f80,
    0xe15a0fa0,0x02830c03,0x01d000b0,0x015b0000,0x028dd060,0x03a00000,
    0x08bd8ff8,0xe2811001,0xe1510004,0xe2822018,0xe2833018,0xbafffff1)
assert struct.unpack_from('<II',data,0x228c1b4-base)==(0x22ce288,0x22ce58a)
symbols=Path('../config/eur/arm9/overlays/ov002/symbols.txt').read_text()
addr={n:int(x,16) for n,x in re.findall(r'^(\w+) kind:function.*?addr:(0x[0-9a-f]+)',symbols,re.M)}
rows=re.findall(r'\{ (0x[0-9a-f]+), test_(\w+) \}',Path('pc/ai/data_ov002_022c9ad0.c').read_text())
assert len(rows)==276
for i,(key,fn) in enumerate(rows):
    assert struct.unpack_from('<II',data,0x022c9ad0-base+8*i)==(int(key,16),addr[fn])
units=['battle/func_ov002_02297158','battle/func_ov002_02297d68','replies/candidate']
def orig(s):
    return Path('../src/overlay002/func_ov002_'+s+'.c').read_text()
s=orig('02297158')
a=s[:s.index('struct Card97050')]+s[s.index('struct Slot'):s.index('extern char')]+s[s.index('int func_ov002_02297158('):]
a=re.sub(r'\bCard\b','Raw',a).replace('func_ov002_02297158','eur_test')
a=a.replace('data_ov002_022cf16c','((char *)&data_ov002_022cf16c)').replace('data_ov002_022d016c','((char *)&data_ov002_022cf16c+0x1000)')
s=orig('02297d68')
b=s[:s.index('extern char')]+s[s.index('static inline int CountTargets'):]
b=b.replace('CountTargets','EurTargets').replace('func_ov002_02297d68','eur_turn')
b=b.replace('data_ov002_022cf16c','((char *)&data_ov002_022cf16c)').replace('data_ov002_022d016c','(*(struct State *)((char *)&data_ov002_022cf16c+0x1000))')
b=b.replace('data_ov002_022c9ad0','raw_rows').replace('func_ov002_02297158(player, rec)','probe(player,rec-raw_rows,rec->id)')
b=b.replace('static inline int EurTargets','static struct Rec raw_rows[276];\nstatic inline int EurTargets')
s=orig('0228bcd0')
c=s[s.index('typedef struct { u16 side'):s.index('extern char')]+s[s.index('int func_ov002_0228bcd0('):]
c=re.sub(r'\bCard\b','Raw',c).replace('func_ov002_0228bcd0','eur_reply')
c=c.replace('data_ov002_022ce288','((char *)&data_ov002_022ce288)').replace('data_ov002_022ce58a','((char *)&data_ov002_022ce288+0x302)')
table='const PcAiEntry data_ov002_022c9ad0[]={'+','.join('{'+key+',hook}' for key,_ in rows)+'};\n'
table+='static int real[]={'+','.join(str({'func_ov002_0229110c':1,'func_ov002_022912c8':2}.get(fn,0)) for _,fn in rows)+'};\n'
handler=Path('../src/overlay002/func_ov002_022912c8.c').read_text().replace('Card','HandlerCard')
handler+=Path('../src/overlay002/func_ov002_0227da98.c').read_text()
handler+=Path('../src/overlay002/ov002_0229110c.c').read_text()
# All five input tables, including the two halfword lists.
keys=[]
for addr,n,stride in [(0x22c8610,23,2),(0x22c863e,61,2),(0x22c86b8,93,8),
                      (0x22c89a0,202,8),(0x22c9ad0,276,8)]:
    fmt='<H' if stride==2 else '<I'
    keys.extend(struct.unpack_from(fmt,data,addr-base+stride*i)[0] for i in range(n))
assert len(keys)==655 and all(0<key<8192 for key in keys)
table+='static const int reply_ids[]={'+','.join(map(str,keys))+'};'
src=Path(__file__).with_suffix('.inc').read_text()
pair(src.replace('/* EUR */',a+b+c).replace('/* TABLE */',table).replace('/* RULES */',handler),[])
