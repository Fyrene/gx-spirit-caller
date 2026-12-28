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
