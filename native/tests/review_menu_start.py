"""Solo message open. Run from native with the EUR image argument and WINCC."""
from pathlib import Path
import os, re, shlex, subprocess as sp, sys, tempfile
rom=str(Path(sys.argv[1]).resolve())
template=Path(__file__).with_suffix('.inc').read_text()
s=Path('../src/overlay002/func_ov002_0229f9a4.sp1p2.c').read_text()
s=s[s.index('#define REG_SUB_DISPCNT'):]
s=re.sub(r'0x0400([0-9a-f]{4})',r'(host_io+0x\1)',s)
s=s.replace('func_ov002_0229f9a4(Menu *self, int mode, u32 text','eur_open(PcMenu *self, int mode, uintptr_t text')
s=s.replace('LoadRequest request','BackgroundLoad request')
for orig,dst in [('task','file'),('src','map'),('dst','tileOffset'),('layer','extendedSlot'),('kind','layer'),('size','paletteOffset'),('bit4','useExtendedPalette')]:
    s=s.replace('request.'+orig,'request.'+dst)
for orig,dst in [('f0','choice'),('f4','mode'),('shown','active'),('top','position')]:
    s=s.replace('self->bar.'+orig,'slider.'+dst)
for old,new in [('022d016c.fd04','duelKind'),('022d016c.fd00','winner'),('022d016c.result','dialogResult'),('022d0e64','(int)phase'),('022d0250','records')]:
    s=s.replace('data_ov002_'+old,'(int)data_ov002_022cf16c.phase' if old=='022d0e64' else 'data_ov002_022cf16c.'+new)
s=s.replace('022d1a9c.f38','022d1a9c.preference').replace('022cd73c.player','022cd73c[1]')
s=s.replace('self->f48','self->redraw').replace('gSharedState.flag','(gSharedState.padd58[0xe64-0xd58]&2)')
a=s.index('if (Link_GetKind() == 2) {')
s=s[:a]+'CHECK(!Link_GetKind());\n'+s[s.index('data_ov002_022d0f2c.delay',a):]
template=template.replace('/* EUR */',s)

with tempfile.TemporaryDirectory() as tmp:
    test=Path(tmp)/'room.c'
    test.write_text(template)
    for target,compiler in [('host','cc'),('win64',os.environ['WINCC'])]:
        cc=shlex.split(compiler)+'-DGX_DIRECT -std=c11 -O2 -Wall -Wextra -Werror -fno-strict-aliasing -I. -Ipc -I../include -I../libs/nitro/include'.split()
        sp.run(cc+['-c','pc/menu/open.c','-o',Path(tmp)/'full.o'],check=True)
        exe=Path(tmp)/(target+'.exe')
        sp.run(cc+[test,f'build/direct/{target}/libgxpc.a','-lm','-o',exe],check=True)
        win=target=='win64'
        sp.run((['wine'] if win else [])+[exe,('Z:' if win else '')+rom],cwd='build/solo',check=True)
