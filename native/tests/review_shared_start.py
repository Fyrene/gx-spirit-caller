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

import re
units=['resolve/func_ov002_021f5824']
main=Path('../src/overlay002')
def get(n):return body(main/(n+'.c'),n)
catalog=Path('pc/effects/catalog.c').read_text()
ids=re.findall(r'\{ (0x[0-9a-f]+), .*Start_func_ov002_021f(?:5824|81a4),',catalog)
assert len(ids)==len(set(ids))==14
assert 'Activate_func_ov002_02200908, Start_func_ov002_021f5824' in next(x for x in catalog.splitlines() if '{ 0x15f1,' in x)
assert 'if (other == 0) return 0;' in get('func_ov002_02200908')
assert 'if (other == 0) return 0;' in body('pc/activate/func_ov002_02200908.c','func_ov002_02200908')
assert 'p->field6' in get('Ov002_TargetsOneMonsterSlot')
assert 'return pc_call_##name(card, previous);' in Path('pc/links/dispatch.c').read_text()
assert 'GX_PREVIOUS(func_ov002_021f5824)' in Path('pc/resolve/phases.inc').read_text()
for i in ('021ff320','021ff3bc','021f49d0','021f4a4c'):
    s=get('func_ov002_'+i)
    assert 'unused1' in s and 'unused1' not in s.split('{',1)[1]
n='func_ov002_021f5824'
eur=get(n).replace(n,'original').replace('(int)self','self').replace('(int)arg1','(arg1?0x2021800:0)')
eur=eur.replace('func_ov002_021f49d0((struct Func021f49d0Self *)self,(arg1?0x2021800:0))','func_ov002_021f49d0((struct Func021f49d0Self *)self)')
src=Path(__file__).with_suffix('.inc').read_text()
pair(src.replace('/* IDS */',','.join(ids)).replace('/* ORIGINAL */',get('Ov002_TargetsOneMonsterSlot')+eur),[])
