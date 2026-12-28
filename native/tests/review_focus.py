"""Run from native with WINCC and the solo duel records."""
from pathlib import Path
import os, re, shlex, subprocess as sp, tempfile
template=Path(__file__).with_suffix('.inc').read_text()
for suffix in ['84c0','859c','540c']:
    name='func_ov002_022b'+suffix
    body=Path('../src/overlay002/'+name+'.c').read_text()
    body=body[body.index('\n',body.index(' '+name+'(')):]
    if suffix=='540c':
        body='{\n'+body
        body=body.replace('func_ov002_022b859c(data_ov002_022d1b7c)','eur859c(&slot)')
        body,n=re.subn(r'HW\((0x\w+)\) = (.*);',r'port(\1, \2);',body)
        assert n==30
    elif suffix=='859c':
        body=body.replace('int obj;', 'void *obj;').replace('Obj02025880','PcCardObject')
    template=template.replace('/* '+suffix+' */',body)

with tempfile.TemporaryDirectory() as tmp:
    test=Path(tmp)/'focus.c'
    test.write_text(template)
    for target,compiler in [('host','cc'),('win64',os.environ['WINCC'])]:
        cc=shlex.split(compiler)+'-DGX_DIRECT -std=c11 -O2 -Wall -Wextra -Werror -fno-strict-aliasing -I. -Ipc -I../include -I../libs/nitro/include'.split()
        for unit in ['pc/func_ov002_022b84c0.c','pc/focus_draw.c']:
            sp.run(cc+['-c',unit,'-o',Path(tmp)/'full.o'],check=True)
        exe=Path(tmp)/(target+'.exe')
        sp.run(cc+[test,f'build/direct/{target}/libgxpc.a','-lm','-o',exe],check=True)
        win=target=='win64'
        sp.run((['wine'] if win else [])+[exe],cwd='build/solo',check=True)
