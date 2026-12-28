"""Run from native with WINCC."""
from pathlib import Path
import os, shlex, subprocess as sp, tempfile

def body(path, name):
    s=Path(path).read_text()
    i=s.index('int '+name+'(')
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

import sys,re,struct
sys.path.insert(0,str(Path.cwd()))
from overlay_data import backwards
units=['model_material']
image=Path(sys.argv[1]).read_bytes()
off,_,base,length=struct.unpack_from('<4I',image,32)
raw=image[off:off+length]
arm=backwards(raw,length+int.from_bytes(raw[-4:],'little'))
for address,word in [(0x200d804,0xe58d000c),(0x200d814,0xba000012),(0x200d860,0xe58d000c),(0x200d9d4,0xe59d100c),(0x20b4a08,12)]:
    assert struct.unpack_from('<I',arm,address-base)[0]==word
table=arm[0x020bef80-base:0x020c2f80-base]
paths='const short gSinCosTable[]={'+','.join(map(str,struct.unpack('<8192h',table)))+'};'
f='../src/main/func_0200cf88.sp1p2.c'
s=Path(f).read_text()
types=s[s.index('typedef struct'):s.index('extern void')]
eur=body(f,'func_0200cf88').replace('func_0200cf88','original').replace('int format;','int format=seed;')
eur=eur.replace('idx < o->','(unsigned)idx < o->')
eur=eur.replace('gObject3dState','state').replace('data_020b4a08','12').replace('1 << idx','1u << idx')
eur=re.sub(r' +DC_StoreRange.*','',eur)
eur=re.sub(r'\b(Texture|Palette|Entry|Obj|Resource)\b',r'E\1',types+eur)
pc=body('pc/model_material.c','func_0200cf88').replace('func_0200cf88','native_material')
pc=pc.replace('camera_identity(3);','REG_MTX_MODE = 3; REG_MTX_IDENTITY = 0;').replace('camera_select(2);','REG_MTX_MODE = 2;')
def instrument(s):
    for i,reg in enumerate(('DIF_AMB','SPE_EMI','POLYGON_ATTR','MTX_MODE','MTX_IDENTITY')):
        s=re.sub('REG_'+reg+r' = ([^;]+);',lambda m:'push('+str(i)+', '+m[1]+');',s)
    s=s.replace('G3_LoadMtx43(matrix);','for(i=0;i<12;i++)push(5,matrix[i]);')
    s=s.replace('func_0200cf64(paladdr, format);','push(8,paladdr >> (format==2 ? 3 : 4));')
    s=s.replace('func_0200ce5c(o, texture, e, texgen, texaddr);','push(6,texaddr);push(7,texgen);push(9,texture?texture->'+('format' if 'ETexture' in s else 'a')+':0);')
    return s
src=Path(__file__).with_suffix('.inc').read_text()
pair(src.replace('/* SOURCES */',paths+instrument(eur)+instrument(pc)),[])
