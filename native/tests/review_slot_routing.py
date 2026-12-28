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

def orig(s):
    return Path('../src/overlay002/func_ov002_'+s+'.c').read_text()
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
units=['links/func_ov002_0228fa1c','effects/search','links/slot_selection']
name='func_ov002_0228fa1c'
eur=orig('0228fa1c')
eur=eur[eur.index('void '+name):].replace(name,'original').replace('Filter cb','PcFit *cb')
eur=eur.replace('*(void **)(data_ov002_022ce288 + 0x48c)','current').replace('*(unsigned char **)(data_ov002_022ce288+0x48c)','(unsigned char*)current')
eur=eur.replace('data_ov002_022d016c.player','data_ov002_022cf16c.selectionPlayer').replace('(void *)player','player')
eur=eur.replace('func_ov002_0228dc90','eur_previous').replace('    case 0x1:', '    /* fall through */\n    case 0x1:')
mask=orig('02257750')
mask=mask[mask.index('u32 func_ov002_02257750'):].replace('s32','int')
mask=mask.replace('char *p;', 'unsigned char *p;')
eur=(mask+eur).replace('func_ov002_02257750','raw_mask').replace('data_ov002_022cf16c +','(unsigned char*)&data_ov002_022cf16c +')
m=Path('pc/effects/search.c').read_text()
i=m.index('unsigned func_ov002_02257750')
pc+=m[i:m.index('\n}',i)+2]
for k in ('0228c864','0228cb48'):
    pc+=body('../src/overlay002/func_ov002_'+k+'.c','func_ov002_'+k)
rank=body("../src/overlay002/func_ov002_0228de58.c","func_ov002_0228de58")
pc+=rank
eur=rank.replace("func_ov002_0228dc90","eur_previous").replace("func_ov002_0228de58","eur_rank")+eur.replace("func_ov002_0228de58","eur_rank")
src=Path(__file__).with_suffix('.inc').read_text()
pair(src.replace('/* SOURCES */',t+b+pc+eur),[])
