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

import struct,sys
sys.path.insert(0,str(Path.cwd()))
from overlay_data import overlay
base,data=overlay(Path(sys.argv[1]).read_bytes(),2)
for at,value in [(0x0228dc9c,0xe592048c),(0x0228dca4,0xe2504018),
                 (0x0228dcac,0xe1d400b2),(0x0228dcc0,0xe1d400b6),
                 (0x0228dd08,0xe1d400b6),(0x021b6300,0xe15411b6)]:
    assert struct.unpack_from('<I',data,at-base)[0]==value
units=['effects/query','links/slot_selection']
def orig(s):
    return Path('../src/overlay002/func_ov002_'+s+'.c').read_text()
a=orig('021b59b0')
a=a[a.index('struct node'):a.index('extern u16')]+a[a.index('int func_ov002_021b59b0'):]
a=a.replace('func_ov002_021b59b0','eur_query').replace('(int)self','self').replace('Ov002_GetTargetSlot(self','Ov002_GetTargetSlot((void *)self')
b=orig('0228dc90')
b=b[b.index('struct DcNode'):].replace('func_ov002_0228dc90','eur_previous')
b=b.replace('u16 b0 : 1;', 'u16 b0 : 1, remaining : 15;')
b=b.replace('(CE288->f_48c - 0x18)','((char *)current - 0x18)').replace('(struct node *)node','(void *)node')
s=Path('pc/links/slot_selection.c').read_text()
pc=s[s.index('static PcTrigger *previous_owner'):s.index('\n}',s.index('static PcTrigger *previous_owner'))+2]
pc+=body('pc/links/slot_selection.c','func_ov002_0228dc90')
t=Path('../src/overlay002/Ov002_GetTargetSlot.c').read_text()
t=t[t.index('typedef struct { u16 b0'):].replace('extern u16 data_ov002_022ce720[];','#define data_ov002_022ce720 data_ov002_022ce288.list_ring')
t=t.replace('Ov002_GetTargetSlot','target').replace('struct node *arg0','PcTrigger *arg0').replace('arg0->arr8','arg0->target_slots').replace('arg0->f18','arg0->extra')
src=Path(__file__).with_suffix('.inc').read_text()
pair(src.replace('/* SOURCES */',t+a+b+pc),[])
