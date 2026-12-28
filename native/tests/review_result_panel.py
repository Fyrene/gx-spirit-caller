"""Run from native with the EUR image argument and WINCC, solo only."""
from pathlib import Path
import os, re, shlex, subprocess as sp, sys, tempfile
rom=str(Path(sys.argv[1]).resolve())
template=Path(__file__).with_suffix('.inc').read_text()
init=Path('../src/overlay002/func_ov002_022b1570.c').read_text()
init=init[init.index('void func_ov002_022b1570('):].replace('func_ov002_022b1570(State','eur_init(PcMenu')
init=init.replace('Obj obj','BackgroundLoad obj').replace('obj.task','obj.file').replace('obj.flags','obj.layer')
init=init.replace('obj.dest','obj.tileOffset').replace('obj.size','obj.paletteOffset')
init=re.sub(r'\(int \*\)0x05000([0-9a-f]{3})',r'(host_palette+0x\1)',init)
init=init.replace('(char *)0x06600000','(char *)host_obj_tiles[1]').replace('(char *)0x1','0x1')
init=init.replace('origin = data_ov002_022ca528[1];','memcpy(&origin,data_ov002_022ca528+3,3);')
init=init.replace('gTextState,','&gTextState,').replace('gSave.mode','gSave.language').replace('gSave.options','gSave.looks')
init=init.replace('p->value','p->f5c').replace('gSharedState[0x2eb]','gSharedState.opponentFriend')
draw=Path('../src/overlay002/func_ov002_022b26fc.c').read_text()
draw=draw[draw.index('#define PARTNER'):].replace('func_ov002_022b26fc(Menu','eur_draw(PcMenu')
draw=draw.replace('Sprite','ResultSprite').replace('gSave->partner','gSave.looks').replace('gSave->money','gSave.points')
draw=draw.replace('gSave->language','gSave.language').replace('gSharedState.unkbac','gSharedState.opponentFriend')
for field,native in [('held','index'),('rows','count'),('timer','fade'),('scrollable','f3c'),('width','f5c')]:
    draw=draw.replace('self->'+field,'self->'+native)
for addr in ['599e','59a0','59a4','59a8','59cc','59d0']:
    pos=int('0210'+addr,16)-0x02104f4c
    expr='((char *)&gSave+'+hex(pos)+')'
    token='data_0210'+addr
    if pos<0xa80:
        expr=('(u16 *)' if addr in ['599e','59a4'] else '(int *)')+expr
        token='&'+token
    draw=draw.replace(token,expr)
draw=draw.replace('Player_GetNextLevelExp(*level)','(int)Player_GetNextLevelExp(*level)')
template=template.replace('/* EUR */',init+'\n'+draw)

with tempfile.TemporaryDirectory() as tmp:
    test=Path(tmp)/'room.c'
    test.write_text(template)
    for target,compiler in [('host','cc'),('win64',os.environ['WINCC'])]:
        cc=shlex.split(compiler)+'-DGX_DIRECT -std=c11 -O2 -Wall -Wextra -Werror -fno-strict-aliasing -I. -Ipc -I../include -I../libs/nitro/include'.split()
        for unit in ['result','result_draw']:
            sp.run(cc+['-c','pc/menu/'+unit+'.c','-o',Path(tmp)/'full.o'],check=True)
        exe=Path(tmp)/(target+'.exe')
        sp.run(cc+[test,f'build/direct/{target}/libgxpc.a','-lm','-o',exe],check=True)
        win=target=='win64'
        sp.run((['wine'] if win else [])+[exe,('Z:' if win else '')+rom],cwd='build/solo',check=True)
