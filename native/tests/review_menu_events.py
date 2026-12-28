"""Replay EUR input functions with their inlined list and press helpers."""
from pathlib import Path
import os, re, shlex, subprocess as sp, tempfile
template=Path(__file__).with_suffix('.inc').read_text()
def body(key):
    s=Path('../src/overlay002/func_ov002_022'+key+'.c').read_text()
    s=s[s.index('void func_ov002_022'+key+'('):]
    s=s.replace('func_ov002_022'+key+'(', 'eur_'+key+'(')
    s=s.replace('gKeys.repeat','gKeys.repeated').replace('gSharedState.flag','(gSharedState.padd58[0xe64-0xd58]&2)')
    s=re.sub(r'\((?:struct Self0229f160|Self|ObjA16|state_ov002_022ac028_t) \*\)','',s)
    s=s.replace('struct Obj *','PcMenuButton *').replace('Obj *','PcMenuButton *')
    s=s.replace('Menu *','PcMenu *').replace('State *s','PcMenu *s')
    s=s.replace('func_ov002_0229f1e0(','eur_9f1e0(').replace('func_ov002_022ad134(','eur_ad134(').replace('func_ov002_022acd4c(','eur_acd4c(')
    if key=='9f1e0':
        s=s.replace('022d0f2c.value','022d0f2c.busy').replace('data_ov002_022d11bc.value','pc_menu_state()->mode')
        s=s.replace('data_ov002_022d016c[0x33e]','(int)data_ov002_022cf16c.phase')
    if key=='acd4c':
        s=s.replace('(struct F022afb8c_Self *)s->scroll','pc_menu_slider(s)')
        s=s.replace('s->f21c','slider.active').replace('s->f234','slider.position')
        for field,target in [('f4','mode'),('f28','scroll'),('f60','cursor'),('f18','invalid'),('f20','index'),('f194','options'),('objects','buttons'),('f14','selection')]:
            s=s.replace('s->'+field,'s->'+target)
        s=s.replace('Pair pos','PcMenuPoint pos').replace('func_ov002_022a2a40(s,','point(s,')
    if key=='a19a8':
        s=s.replace('s->buttons','s->options').replace('s->button[','s->buttons[').replace('s->focus','s->selection')
        s=s.replace('Pair positions = data_ov002_022ca3d0;', 'int *positions=data_ov002_022ca3d0;').replace('positions.v','positions')
    if key=='a1e60':
        s=s.replace('self->enabled','self->f40').replace('self->kind','self->cursor')
    if key=='ad134':
        s=s.replace('p->choice','p->selection')
    return s
template=template.replace('/* EUR */','\n'.join(body(k) for k in ('9f1e0','ad134','acd4c','a19a8','a1e60')))

with tempfile.TemporaryDirectory() as tmp:
    test=Path(tmp)/'events.c'
    test.write_text(template)
    for target,compiler in [('host','cc'),('win64',os.environ['WINCC'])]:
        cc=shlex.split(compiler)+'-DGX_DIRECT -std=c11 -O2 -Wall -Wextra -Werror -fno-strict-aliasing -I. -Ipc -I../include -I../libs/nitro/include'.split()
        for unit in ['pc/menu/menu_input.c']:
            sp.run(cc+['-c',unit,'-o',Path(tmp)/'full.o'],check=True)
        exe=Path(tmp)/(target+'.exe')
        sp.run(cc+[test,f'build/direct/{target}/libgxpc.a','-lm','-o',exe],check=True)
        win=target=='win64'
        sp.run((['wine'] if win else [])+[exe],cwd='build/solo',check=True)
