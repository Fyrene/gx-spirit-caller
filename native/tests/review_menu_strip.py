"""Run from native with WINCC. No original data is written to the tree."""
from pathlib import Path
import os, shlex, subprocess as sp, tempfile
producer=Path('../src/overlay002/func_ov002_021afc6c.c').read_text()
assert producer.count('0x400')==producer.count('0x800;')==1
assert 'case 0x40: flags |= 0x400; break;' in producer
assert 'case 0x80: flags = (flags & 0x3f)|0x800; break;' in producer
s=Path('../src/overlay002/func_ov002_022ad5d8.cpp').read_text()
s=s[s.index('extern "C" void func_ov002_022ad7e4('):]
s=s.replace('func_ov002_022ad7e4(Menu','eur_draw(PcMenu').replace('p->phase','p->fade')
s=s.replace('p->start','p->scroll').replace('p->state','p->invalid')
s=s.replace('Pair pos = func_ov002_022a2a40(p, a);','PcMenuPoint pos;func_ov002_022a2a40(&pos,p,a);')
s=s.replace('p->slider.draw();','pc_draw_menu_slider(p);')
s=s.replace('*(u16 *)0x0500077e','palette[1]').replace('*(u16 *)0x0500077c','palette[0]')
s=s.replace('if (flags & 63) {','if (flags & 63) { CHECK((flags & 0xc00)!=0xc00);')
template=Path(__file__).with_suffix('.inc').read_text().replace('/* EUR */',s)
with tempfile.TemporaryDirectory() as tmp:
    test=Path(tmp)/'strip.cpp'
    test.write_text(template)
    wincc=shlex.split(os.environ['WINCC'])
    wincc[wincc.index('cc')]='c++'
    for target,cc in [('host',['g++']),('win64',wincc)]:
        flags='-DGX_DIRECT -std=c++17 -O2 -Wall -Wextra -Werror -fno-strict-aliasing -fno-exceptions -fno-rtti -I. -Ipc'.split()
        sp.run(cc+flags+['-c','pc/menu/strip.cpp','-o',Path(tmp)/'full.o'],check=True)
        obj=Path(tmp)/'strip.o'
        sp.run(cc+flags+['-c',test,'-o',obj],check=True)
        exe=Path(tmp)/(target+'.exe')
        win=target=='win64'
        link=shlex.split(os.environ['WINCC']) if win else ['cc']
        sp.run(link+[obj,'-o',exe],check=True)
        sp.run((['wine'] if win else [])+[exe],check=True)
