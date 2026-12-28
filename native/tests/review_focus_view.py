"""Run from native with WINCC. Only replay the two solo focus switches."""
from pathlib import Path
import os, re, shlex, subprocess as sp, tempfile
template=Path(__file__).with_suffix('.inc').read_text()
assert 'headers+=(0x020ce380,' in Path('duel_scripts.py').read_text()
for suffix in ['b5180','9a414']:
    name='func_ov002_022'+suffix
    body=Path('../src/overlay002/'+name+'.c').read_text()
    body=body[body.index('void '+name+'('):].replace(name,'eur_'+suffix)
    if suffix=='b5180':
        body=body.replace('int *obj = r0arg;', 'PcScriptSlot **obj = &((PcCardFocus *)r0arg)->script;')
        body=body.replace('(int)Script_Open','Script_Open').replace('(int *)*obj','*obj')
        body,n=re.subn(r'\*\(volatile unsigned (short|int) (?:\*)\)0x0400([0-9a-f]{4})',
                       r'(*(volatile unsigned \1 *)(host_io+0x\2))',body)
        assert n==11,n
    else:
        body=body.replace('func_ov002_022b5180','eur_b5180')
    template=template.replace('/* '+suffix+' */',body.rstrip())

with tempfile.TemporaryDirectory() as tmp:
    test=Path(tmp)/'view.c'
    test.write_text(template)
    for target,compiler in [('host','cc'),('win64',os.environ['WINCC'])]:
        cc=shlex.split(compiler)+'-DGX_DIRECT -std=c11 -O2 -Wall -Wextra -Werror -fno-strict-aliasing -I. -Ipc -I../include -I../libs/nitro/include'.split()
        for unit in ['pc/focus_layers.c','pc/focus_switch.c']:
            sp.run(cc+['-c',unit,'-o',Path(tmp)/'full.o'],check=True)
        exe=Path(tmp)/(target+'.exe')
        sp.run(cc+[test,f'build/direct/{target}/libgxpc.a','-lm','-o',exe],check=True)
        win=target=='win64'
        sp.run((['wine'] if win else [])+[exe],cwd='build/solo',check=True)
