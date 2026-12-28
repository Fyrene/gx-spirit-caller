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

units=['chain','links/local']
eur=body('../src/overlay002/func_ov002_021e3dac.c','func_ov002_021e3dac')
eur=eur.replace('struct Card','PcTrigger').replace('data_ov002_022ce588','cards')
eur=eur.replace('struct Scan *bits=&data_ov002_022ce58a','PcTrigger *bits=&cards')
eur=eur.replace('(int)prev','prev').replace('(int)&cards','&cards').replace('(struct Arg1 *)last','last')
eur=eur.replace('func_ov002_021e2e38((struct Ov002Self2 *)p)','0')
eur=eur.replace('data_ov002_022cd968.u.f.b13','F & 0x2000').replace('data_ov002_022cd968.u.f.b11','F & 0x800')
eur=eur.replace('S.card=p;', 'owner=p;')
for a,b in [('current','depth'),('count','secondary_count'),('scan','pending'),('state','chain_step'),('f598','chain_active'),('f5a0','resolving'),('f5a4','resolution_step'),('f5b4','first_result'),('f5b8','second_result'),('f5bc','callback_step'),('f5d4','reactions.count'),('f5d8','reactions.blocked'),('f67c','reactions.reserved'),('f688','reactions.running'),('f68c','reactions.result')]:
    eur=eur.replace('S.'+a,'q.'+b)
eur=eur.replace('i<q.secondary_count','i<(int)q.secondary_count').replace('q.depth<q.secondary_count','q.depth<(int)q.secondary_count')
eur=eur.replace(' case 3:', ' /* fall through */\n case 3:').replace(' case 5:', ' /* fall through */\n case 5:')
for n in (7,12,14):eur=eur.replace(' case '+str(n)+':',' /* fall through */\n case '+str(n)+':')
# Compare all switch arms, including the ones that can request more
# insertions than the separate insertion routine can safely accept.
def check_builder():
    local=Path('pc/links/local.c').read_text()
    for binding in ['.flags = &data_ov002_022cdc68', '.highlight = pc_chain_highlight',
                    '.dispatch = pc_chain_dispatch', '.offer = offer',
                    'return pc_build_chain(&data_ov002_022ce288, &chain);']:
        assert binding in local
    pc=body('pc/chain.c','pc_build_chain')
    def start(s):
        return s[s.index(' int current='):].replace('/* fall through */','')
    port=start(pc).replace('events->','q.').replace('*chain->flags','F')
    port=port.replace('chain->owner=p; pc_swap_list_owner(p);','owner=p;')
    port=port.replace('remote(chain,p)','0').replace('offer(chain,last,','func_ov002_021e3968(last,')
    port=port.replace('chain->highlight(p)','func_ov002_02257db4(p)')
    for k,target in enumerate(('02257c54','02257ca8')):
        port=port.replace(f'chain->dispatch(p,prev,{k})',f'func_ov002_{target}(p,prev)')
    ref=start(eur)
    for off,key in [('0xd0c','linked'),('0xcec','turnPlayer'),('0xcf8','phase')]:
        ref=ref.replace('D('+off+')','data_ov002_022cf16c.'+key)
    ref=ref.replace('func_ov002_0229cd70(&cards[i],&cards[i+1],24);','cards[i]=cards[i+1];')
    assert ref.split()==port.split()
check_builder()
src=Path(__file__).with_suffix('.inc').read_text()
pair(src.replace('/* ORIGINAL */',eur),[])
