"""Run from native with the EUR image argument and WINCC."""
from pathlib import Path
import os, shlex, struct, subprocess as sp, sys, tempfile
sys.path.insert(0,str(Path.cwd()))
from overlay_data import backwards
image=Path(sys.argv[1]).read_bytes()
off,_,base,length=struct.unpack_from('<4I',image,32)
raw=image[off:off+length]
arm=backwards(raw,length+int.from_bytes(raw[-4:],'little'))
table=arm[0x020bef80-base:0x020c2f80-base]
assert len(table)==16384
def src(key):
    return Path('../src/overlay002/func_ov002_0229'+key+'.c').read_text()
rot=src('d258')
rot=rot[rot.index('void func_ov002_0229d258('):].replace('func_ov002_0229d258','eur_rot')
rot=rot.replace('int matrix[4];','struct Mtx22 matrix;').replace('(matrix,','(&matrix,').replace('98, matrix)','98, &matrix)')
rot=rot.replace('data_020bff80','(gSinCosTable+2048)').replace('data_020c1f80','(gSinCosTable+6144)')
draw=src('d5c0')
draw=draw[draw.index('static inline void set_sprite'):].replace('set_sprite','eur_pack').replace('func_ov002_0229d5c0','eur_draw')
draw=draw.replace('int matrix[4], scaled[4];','struct Mtx22 matrix; int scaled[4];')
draw=draw.replace('MTX_Rot22_(matrix,','MTX_Rot22_(&matrix,').replace('MTX_ScaleApply22(matrix,','MTX_ScaleApply22(matrix.m,')
draw=draw.replace('(int *)0x04001050','host_io+0x1050').replace('p->view ==','(unsigned)p->view ==')
pos=src('ec04')
pos=pos[pos.index('Vec func_ov002_0229ec04('):].replace('func_ov002_0229ec04(Obj *obj, int unused1)','eur_pos(Obj *obj)')
pos=pos.replace('func_ov002_0229ea40','given_pos')
rotation=Path('pc/board_rotation.c').read_text().replace('extern unsigned char data_ov002_022d0f98','extern char data_ov002_022d0f98')
template=Path(__file__).with_suffix('.inc').read_text().replace('#include "pc/board_rotation.c"',rotation).replace('/* EUR */',rot+draw+pos)
with tempfile.TemporaryDirectory() as tmp:
    data=Path(tmp)/'table'
    data.write_bytes(table)
    test=Path(tmp)/'nodes.c'
    test.write_text(template)
    for target,compiler in [('host','cc'),('win64',os.environ['WINCC'])]:
        cc=shlex.split(compiler)+'-DGX_DIRECT -std=c11 -O2 -Wall -Wextra -Werror -fno-strict-aliasing -I. -Ipc -I../include -I../libs/nitro/include'.split()
        for unit in ['board_rotation','func_ov002_0229d5c0','func_ov002_0229ec04']:
            sp.run(cc+['-c','pc/'+unit+'.c','-o',Path(tmp)/'full.o'],check=True)
        exe=Path(tmp)/(target+'.exe')
        sp.run(cc+[test,f'build/direct/{target}/libgxpc.a','-lm','-o',exe],check=True)
        win=target=='win64'
        sp.run((['wine'] if win else [])+[exe,('Z:' if win else '')+str(data)],check=True)
