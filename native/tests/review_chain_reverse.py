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

units=['resolve_chain']
eur=body('../src/overlay002/func_ov002_021e4ba8.c','func_ov002_021e4ba8')
for a,b in [('480','secondary_count'),('484','depth'),('488','pending'),('48c','owner'),('5a0','resolving'),('5a4','resolution_step'),('5a8','result'),('5ac','target'),('5b0','attempt'),('5d4','reactions.count'),('5d8','reactions.blocked'),('688','reactions.running')]:
    eur=eur.replace('data_ov002_022ce288.f'+a,'q.'+b if b!='owner' else 'bound')
eur=eur.replace('data_ov002_022d016c.fD0C','duel->linked').replace('data_ov002_022d016c.turn','duel->turnPlayer').replace('data_ov002_022d016c.flags','duel->flags').replace('data_ov002_022d0e6c.result','duel->replyValues[0]')
eur=eur.replace('struct Record','PcTrigger').replace('data_ov002_022ce588','cards')
eur=eur.replace('data_ov002_022ce58a[(u32)current].index','r->index').replace('data_ov002_022ce58a[(u32)current].owner','r->owner')
eur=eur.replace('data_ov002_022cf1a2[side&1].slots[index].a6','FIELD(side,index)->value')
eur=eur.replace('((struct ActiveSlot *)(data_ov002_022cf1a4+(r->owner&1)*0x868))[r->index].active','FIELD(r->owner,r->index)->active')
eur=eur.replace('*(u32 *)(data_ov002_022cf1ac+(r->owner&1)*0x868+r->index*20)','FIELD(r->owner,r->index)->flags')
eur=eur.replace('data_ov002_022d0250','((u16*)duel->records)').replace('SLOT(','CARD(')
for a,b in [('index','slot'),('owner','side'),('toggle','flag14'),('key','index'),('count','target_count')]:
    eur=eur.replace('->'+a,'->'+b).replace('tmp.'+a,'tmp.'+b)
eur=eur.replace('func_ov002_0225764c((int)r','pc_target_fits(r').replace('func_ov002_021de598((int)&tmp','move_by_effect(&tmp')
eur=eur.replace('func_ov002_02257cfc((struct Self02257cfc *)r,(int)prev)','pc_resolve_effect(r,prev)')
eur=eur.replace('Ov002_IsTargetStillThere((struct Node *)r','Ov002_IsTargetStillThere(r')
eur=eur.replace('int current=q.secondary_count-1;','int current=(int)q.secondary_count-1;').replace('= &cards[current];','= current<0?NULL:&cards[current];')
eur=eur.replace('->attached','->counter').replace('->a6','->value')
eur=eur.replace('int p,i,id;','int p,i,id; (void)sizeof id;').replace('case 0x1534:', '/* fall through */\n      case 0x1534:')
# Check even the card-specific arms the dynamic fixture does not select.
def normalized(code):
    code=code[code.index(' int i, j, side'):]
    return ''.join(code.replace('/* fall through */','').split())
left=normalized(eur).replace('intp,i,id;(void)sizeofid;', 'intp,i,id;')
right=normalized(body('pc/resolve_chain.c','pc_resolve_chain')).replace('events->','q.')
right=right.replace('chain->owner=r;pc_swap_list_owner(r);','bound=r;')
right=right.replace('intp,i;','intp,i,id;')
right=right.replace('duel->records[r->index].known=1;', '((u16*)duel->records)[r->index*2]|=0x8000;')
assert right.replace('current>=15||r[1].id','r[1].id')==left
assert 'return pc_resolve_chain(&data_ov002_022ce288, &chain);' in Path('pc/links/local.c').read_text()
assert 'return func_ov002_0225764c(card, side, slot);' in Path('pc/links/dispatch.c').read_text()
# In the terminal slot, EUR reads the low halfword of the adjacent count.
eur=eur.replace('r[1].id!=0x1975','successor(r)!=0x1975')
move=body('../src/overlay002/func_ov002_021de598.c','func_ov002_021de598')
move=move.replace('int arg0','PcTrigger *arg0').replace('Ov002_MoveSlotsByEffect','pc_move_trigger_slots')
eur=move+eur.replace('move_by_effect(&tmp','func_ov002_021de598(&tmp')
eur=eur.replace('func_ov002_021de598','eur_move')
src=Path(__file__).with_suffix('.inc').read_text()
import re
native=Path('pc/resolve_chain.c').read_text()
callbacks=set(re.findall(r'\b((?:func_ov002_|Card_|Ov002_|pc_)[A-Za-z0-9_]+)\(',native))
provided=set(re.findall(r'\b(\w+)\([^;{}]*\)\s*{',src))|{'pc_resolve_chain'}
mock=''.join('#define '+n+' observed_'+n+'\n' for n in sorted(provided & callbacks))
src=mock+src
pair(src.replace('/* ORIGINAL */',eur),[])
