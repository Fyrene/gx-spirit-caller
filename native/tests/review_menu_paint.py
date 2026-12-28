"""Run from native with WINCC. No actual display or duel session needed."""
from pathlib import Path
import os, re, shlex, subprocess as sp, tempfile
template=Path(__file__).with_suffix('.inc').read_text()
def eur(key,fields):
    name='func_ov002_022'+key
    s=Path('../src/overlay002/'+name+'.c').read_text()
    s=s[s.index('void '+name+'('):].replace('Menu *s','PcMenu *s')
    s=s.replace('func_ov002_022a2b2c','eur_focus').replace('func_ov002_022a2f58','eur_draw')
    s=s.replace('Pair0229f354','PcMenuPoint').replace('(Self0229f354 *)','').replace('(Self *)','')
    s=s.replace('Button *button','PcMenuButton *button').replace('.f18','.state')
    for a,b in fields.items():
        s=re.sub(r's->'+a+r'\b','s->'+b,s)
    s=s.replace('(int *)0x04001050','host_io+0x1050')
    s=re.sub(r'\(volatile u32 \*\)0x0400(\w{4})',r'(volatile u32 *)(host_io+0x\1)',s)
    s=s.replace('(-y<<16)','((u32)-y<<16)').replace('((s->scroll-17)<<16)','((u32)(s->scroll-17)<<16)')
    return s
focus=eur('a2b2c',dict(timer='fade',focus='selection',button='buttons',f48='redraw',f4c='total',f60='cursor'))
focus=focus.replace('int tile = ((a + 1) * 512 + 0xb980) / 128;', 'int tile = ((a + 1) * 512 + 0xb980) / 128; (void)tile;')
draw=eur('a2f58',dict(f0='active',timer='fade',button='buttons',n='options',f28='scroll',f48='redraw',a='icons[64]',b='icons[65]',c='icons[66]',d='icons[67]'))
pc=Path('pc/menu/focus.c').read_text()
template=template.replace('/* FOCUS */',pc[pc.index('extern struct'):pc.index('static inline int active')]+pc[pc.index('void func_ov002_022a2b2c('):])
template=template.replace('/* EUR */',focus+draw)

with tempfile.TemporaryDirectory() as tmp:
    test=Path(tmp)/'events.c'
    test.write_text(template)
    for target,compiler in [('host','cc'),('win64',os.environ['WINCC'])]:
        cc=shlex.split(compiler)+'-DGX_DIRECT -std=c11 -O2 -Wall -Wextra -Werror -fno-strict-aliasing -I. -Ipc -I../include -I../libs/nitro/include'.split()
        for unit in ['pc/menu/draw.c','pc/menu/focus.c']:
            sp.run(cc+['-c',unit,'-o',Path(tmp)/'full.o'],check=True)
        exe=Path(tmp)/(target+'.exe')
        sp.run(cc+[test,f'build/direct/{target}/libgxpc.a','-lm','-o',exe],check=True)
        win=target=='win64'
        sp.run((['wine'] if win else [])+[exe],cwd='build/solo',check=True)
