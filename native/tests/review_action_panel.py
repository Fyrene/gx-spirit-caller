"""Run from native with the EUR image argument and WINCC."""
from pathlib import Path
import os, shlex, subprocess as sp, sys, tempfile
rom=str(Path(sys.argv[1]).resolve())
sys.path.insert(0,str(Path.cwd()))
from overlay_data import overlay
from prepare import read_file, unpack
import struct
image=Path(rom).read_bytes()
base,ov=overlay(image,2)
def string(addr):
    return ov[addr-base:ov.index(0,addr-base)].decode('ascii')
def source(t):
    return Path('../src/overlay002/func_ov002_022'+t+'.c').read_text()
slider=source('afcf0').replace('position(', 'eur_pos(').replace('func_ov002_022afcf0','eur_slider')
for key in ['afb8c','afc0c']:
    s=source(key)
    slider+=s[s.index('\n}',s.index('struct '))+3:]
panel=source('af304')
panel=panel[panel.index('typedef struct { u16 a:'):panel.index('extern int gSave')]+panel[panel.index('static inline void pos'):]
panel=panel.replace('func_ov002_022af304','eur_panel').replace('Point p, out','PcMenuPoint p, out')
panel=panel.replace('bits=data_ov002_022d1910.bits;', 'memcpy(&bits,data_ov002_022d1910+0x90,2);')
panel=panel.replace('.fd0','.state').replace('.fc8','.focus').replace('(int)m,scale','(struct Mtx22 *)m,scale')
panel=panel.replace('affine<<25','(unsigned)affine<<25').replace('gSharedState +','(char *)&gSharedState +')
panel=panel.replace('(struct Self *)s','(PcActions *)s').replace('022ae374(s,','022ae374((PcActions *)s,')
template=Path(__file__).with_suffix('.inc').read_text().replace('/* SLIDER */',slider).replace('/* PANEL */',panel)
with tempfile.TemporaryDirectory() as tmp:
    test=Path(tmp)/'panel.c'
    test.write_text(template)
    vectors=Path(tmp)/'icons'
    with vectors.open('wb') as out:
        for i in range(11):
            ptr=struct.unpack_from('<I',ov,0x022ca4e4-base+4*i)[0]
            path=string(0x022cc764)%string(ptr)
            assert len(path)<32 and '%' not in path
            raw=unpack(read_file(image,path.lstrip('/').replace('#','E'),ignore_case=True))
            assert raw[:4]==b'NTBG' and raw[16:20]==b'PALT'
            obj=16+struct.unpack_from('<I',raw,20)[0]
            assert raw[obj:obj+4]==b'OBJD'
            meta,size=struct.unpack_from('<I12xI',raw,obj+12)
            start=obj+32+((meta+3)&~3)
            assert 0<size<=2048 and start+size<=len(raw)
            out.write(path.encode().ljust(32,b'\0')+raw[start:start+size].ljust(2048,b'\xa5'))
    for target,compiler in [('host','cc'),('win64',os.environ['WINCC'])]:
        cc=shlex.split(compiler)+'-DGX_DIRECT -std=c11 -O2 -Wall -Wextra -Werror -fno-strict-aliasing -I. -Ipc -I../include -I../libs/nitro/include'.split()
        for unit in ['slider','actions']:
            sp.run(cc+['-c','pc/menu/'+unit+'.c','-o',Path(tmp)/'full.o'],check=True)
        exe=Path(tmp)/(target+'.exe')
        sp.run(cc+[test,f'build/direct/{target}/libgxpc.a','-lm','-o',exe],check=True)
        win=target=='win64'
        prefix='Z:' if win else ''
        sp.run((['wine'] if win else [])+[exe,prefix+rom,prefix+str(vectors)],cwd='build/solo',check=True)
