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

import sys,struct
if len(sys.argv)>1:
    sys.path.insert(0,str(Path.cwd()))
    from overlay_data import overlay
    base,data=overlay(Path(sys.argv[1]).read_bytes(),2)
    assert struct.unpack_from('<I',data,0x229045c-base)[0]==0x22ce288
    assert struct.unpack_from('<6I',data,0x228fa20-base)==(
        0xe59f3a34,0xe1a05000,0xe593048c,0xe1a06001,0xe1a01002,0xebff1f45)
    assert struct.unpack_from('<6I',data,0x2290368-base)==(
        0xe59f00ec,0xe590048c,0xe1d000bc,0xe3500000,0x0a000001,0xebff252c)

def orig(s):
    return Path('../src/overlay002/func_ov002_'+s+'.c').read_text()

# Compare the complete dispatch, including all default and fallthrough
# edges, with arbitrary callback results. Only map the two raw slot
# cursors, the native owner, player token and the level/flag tests.
def check_router():
    name='void func_ov002_0228fa1c('
    ref=orig('0228fa1c').split(name,1)[1]
    port=Path('pc/links/func_ov002_0228fa1c.c').read_text().split(name,1)[1]
    def replace(old,new,count=1):
        nonlocal ref
        assert ref.count(old)==count,old
        ref=ref.replace(old,new)
    replace('Filter cb','PcFit *cb')
    replace('int result = func_ov002_02257750(*(void **)(data_ov002_022ce288 + 0x48c), cb);',
            'PcTrigger *owner = pc_list_owner(); int result = func_ov002_02257750(owner, cb);')
    replace('data_ov002_022d016c.player','data_ov002_022cf16c.selectionPlayer')
    replace('*(unsigned short *)(*(unsigned char **)(data_ov002_022ce288+0x48c)+0xc)',
            'pc_list_owner()->target_slots[2]')
    replace('(void *)player','player')
    replace('unsigned char *p = data_ov002_022cf16c + (player & 1) * 0x868;',
            'const Ov002Slot *slots = data_ov002_022cf16c.players[player].slots;',2)
    replace('CardBits *id = (CardBits *)(p + 0x30);','',2)
    replace(', p += 0x14, id = (CardBits *)((unsigned char *)id + 0x14)','')
    replace(', id = (CardBits *)((unsigned char *)id + 0x14)','')
    replace('id->id','slots[i].card.id',2)
    replace('(((*(u32 *)(p+0x40) >> 22)&1) + ((*(u32 *)(p+0x40) >> 23)&1))',
            '(slots[i].flags & (3u << 22))')
    level=Path('../src/main/Card_GetLevel.c').read_text()
    assert 'unsigned int attr_c : 4;' in level and 'return Card_GetData(id)->attr_c;' in level
    replace('(int)Card_GetLevel','Card_GetLevel')
    loop='i = 0;\n            for (; i < 5; i++, shift++)'
    replace('int '+loop,'for (int i = 0; i < 5; i++, shift++)',2)
    replace(loop,'for (i = 0; i < 5; i++, shift++)')
    port=port.replace('int '+loop,'for (int i = 0; i < 5; i++, shift++)')
    port=port.replace('/* fall through */','').replace('/* 0229036c reloads the owner after the mask callbacks. */','')
    assert ref.split()==port.split()
check_router()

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
a=Path('pc/activation.c').read_text()
owner=a[a.index('PcTrigger *pc_swap_list_owner'):a.index('/* Ov002_CanActivateEffect')]
pair(src.replace('/* OWNER */',owner).replace('/* SOURCES */',t+b+pc+eur),[])

# The two type-10 board filters share the EUR opponent-first fallback.
# Keep the real PC initializers, mask, ranker, RNG and publication.
ground=orig('022423dc').replace('field_08[1]','field_08[5]').replace('func_ov002_022423dc','eur_ground')
seismic=orig('02244b08').replace('func_ov002_02244b08','eur_seismic')
walker=mask.replace('func_ov002_02257750','raw_mask').replace('data_ov002_022cf16c +','(unsigned char*)&data_ov002_022cf16c +')
src=Path(__file__).with_name('review_slot_live.inc').read_text()
pair(src.replace('/* FILTERS */',ground+seismic+walker),[])
