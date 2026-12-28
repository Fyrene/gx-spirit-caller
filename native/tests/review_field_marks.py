"""Run from native with WINCC and the EUR image."""
from pathlib import Path
import os, shlex, subprocess as sp, tempfile

def body(path, name):
    s=Path(path).read_text()
    i=s.index('void '+name+'(')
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

import sys,struct,json
sys.path.insert(0,str(Path.cwd()))
from overlay_data import overlay
base,data=overlay(Path(sys.argv[1]).read_bytes(),2)
def string(addr):
    return data[addr-base:].split(b'\0',1)[0].decode('ascii')
def orig(key):
    return Path('../src/overlay002/func_ov002_022'+key+'.c').read_text()
from overlay_data import backwards
image=Path(sys.argv[1]).read_bytes()
off,_,base,length=struct.unpack_from('<4I',image,32)
raw=image[off:off+length]
arm=backwards(raw,length+int.from_bytes(raw[-4:],'little'))
table=arm[0x020bef80-base:0x020c2f80-base]
assert len(table)==16384
paths='const short gSinCosTable[]={'+','.join(map(str,struct.unpack('<8192h',table)))+'};'
import re
units=['attack_arrow']
s=orig('a9144')
s=s[s.index('typedef struct { u16 side'):s.index('typedef struct { u32 id')]+s[s.index('#define I'):]
s=s.replace('func_ov002_022a9144','eur_arrow').replace('func_ov002_022a6e04','point')
s=s.replace('int mat[4];','struct Mtx22 mat;').replace('(int)mat,','&mat,').replace('0f98,mat)','0f98,&mat)')
s=s.replace('data_ov002_022cf16c[','data_ov002_022cf16c.players[')
s=re.sub(r'\(\(u32\)\(\(([\w.]+)-16\)<<23\)>>7\)',r'(((u32)(\1-16)<<23)>>7)',s)
src=Path(__file__).with_suffix('.inc').read_text()
pair(paths+'\n#define ARROW\n'+src.replace('/* EUR */',s),[])
units=['field_cursor']
s=orig('a96a8')
s=s[s.index('typedef struct { u32 id'):s.index('extern short')]+s[s.index('void func_ov002_022a96a8'):]
s=s.replace('Sprite','EurMark').replace('func_ov002_022a96a8','eur_marks')
s=s.replace('int temp[4], scaled[4], matrix[4];','struct Mtx22 temp,matrix; int scaled[4];')
s=s.replace('(int)temp','&temp').replace('(int)matrix','&matrix').replace('(temp,scaled','(temp.m,scaled').replace('0f98,matrix)','0f98,&matrix)')
s=s.replace('(int *)0x04001050','(void *)(host_io+0x1050)').replace(',self,',',(char *)self,')
s=s.replace('int angle;', 'unsigned angle;')
pc=Path('pc/field_cursor.c').read_text()
pc=pc[:pc.index('\n}',pc.index('void func_ov002_022a96a8'))+2]
pair(paths+'\n'+src.replace('/* EUR */',s).replace('/* PC */',pc),[])
a=orig('a9d9c')
s=a[a.index('struct Mask'):a.index('extern unsigned short')]+a[a.index('void func_ov002_022a9d9c'):]
s=s.replace('func_ov002_022a9d9c','eur_cursor').replace('Sprite ','CursorSprite ')
s=s.replace('data_ov002_022d1a9c','data_ov002_022d1a9c[0]').replace('022cd73c.side','022cd73c[1]')
s=s.replace('0x0500061e','(host_palette+0x61e)').replace('0x0500061c','(host_palette+0x61c)')
pc=Path('pc/field_cursor.c').read_text()
pc=pc[:pc.index('extern void *func_ov002_021afb90')]+ 'void func_ov002_022a6e04(Vec *,char *,int,int,int);\n'+pc[pc.index('extern unsigned short data_ov002_022d1a9c'):]
pc=pc.replace('extern struct {','static struct {')
pair(paths+'\n#define CURSOR\n'+src.replace('/* EUR */',s).replace('/* PC */',pc),[])
