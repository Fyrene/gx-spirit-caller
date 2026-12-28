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

units=['chain']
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
src=Path(__file__).with_suffix('.inc').read_text()
pair(src.replace('/* ORIGINAL */',eur),[])
