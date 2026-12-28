"""Run from native with the EUR image argument and WINCC."""
from pathlib import Path
import os, shlex, subprocess as sp, sys, tempfile
rom=str(Path(sys.argv[1]).resolve())
template=Path(__file__).with_suffix('.inc').read_text()
s=Path('../src/overlay002/func_ov002_022b5590.c').read_text()
types=s[s.index('typedef struct'):s.index('extern void *Script_Open')]
types=types.replace('int *a,*b;', 'PcScriptSlot *a,*b;')
s=s[s.index('void func_ov002_022b5590('):].replace('func_ov002_022b5590','eur_start')
s=s.replace('Fill32(0,data_ov002_022d1b7c,0xd74);','memset(p,0,sizeof *p);')
s=s.replace('(volatile u32 *)0x04000000','(volatile u32 *)host_io')
s=s.replace('data_020e0e70','headers[0]').replace('data_020e5c60','headers[1]')
s=s.replace('gSharedState+0xb84','(char *)&gSharedState+0xb84').replace('(u32)(gSave[1]<<29)>>29','(((unsigned char *)&gSave)[4]&7)')
for addr,offset in [('022ccd22','0'),('022ccd24','1')]:
    s=s.replace('data_ov002_'+addr+'[i].key','pairs[i]['+offset+']')
s=s.replace('(int)q','q').replace('func_ov002_022b9350(p)','eur_texture(p)')
texture=Path('../src/overlay002/func_ov002_022b9350.c').read_text()
texture=texture[texture.index('int func_ov002_022b9350('):]
texture=texture.replace('func_ov002_022b9350(int unused0)', 'eur_texture(Object *unused0)').replace('int h =','(void)unused0; void *h =')
template=template.replace('/* EUR */',types+texture+s)

with tempfile.TemporaryDirectory() as tmp:
    test=Path(tmp)/'room.c'
    test.write_text(template)
    for target,compiler in [('host','cc'),('win64',os.environ['WINCC'])]:
        cc=shlex.split(compiler)+'-DGX_DIRECT -std=c11 -O2 -Wall -Wextra -Werror -fno-strict-aliasing -I. -Ipc -I../include -I../libs/nitro/include'.split()
        sp.run(cc+['-c','pc/board_start.c','-o',Path(tmp)/'full.o'],check=True)
        exe=Path(tmp)/(target+'.exe')
        sp.run(cc+[test,f'build/direct/{target}/libgxpc.a','-lm','-o',exe],check=True)
        win=target=='win64'
        sp.run((['wine'] if win else [])+[exe,('Z:' if win else '')+rom],cwd='build/solo',check=True)
