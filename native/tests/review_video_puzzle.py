"""Run from native with the EUR image argument and WINCC."""
from pathlib import Path
import filecmp, os, re, shlex, struct, subprocess as sp, sys, tempfile
rom=str(Path(sys.argv[1]).resolve())
sys.path.insert(0,str(Path.cwd()))
from overlay_data import backwards
image=Path(rom).read_bytes()
off,_,base,length=struct.unpack_from('<4I',image,32)
raw=image[off:off+length]
arm=backwards(raw,length+int.from_bytes(raw[-4:],'little'))
assert 'data_020c4fe8 kind:data(any) addr:0x020c4fe8' in Path('../config/eur/arm9/symbols.txt').read_text()
names=[]
for ptr in struct.unpack_from('<50I',arm,0x020c4f20-base):
    pos=ptr-base
    assert 0<=pos<len(arm)
    end=arm.index(0,pos)
    assert 0<end-pos<32
    names.append(arm[pos:end].decode('ascii'))
from prepare import read_file
listing=read_file(image,'puzzle',listing=True,ignore_case=True)
missing=[i for i,name in enumerate(names) if name.split('/')[-1] not in listing]
tree=read_file(image,'DataRoom/puzzletree.bin',ignore_case=True)
assert tree[:4]==b'ITTM' and len(tree)==40+28*48
leaves=[r[4]&65535 for r in struct.iter_unpack('<7i',tree[40:]) if not r[3]]
assert len(leaves)==45 and sorted(leaves)==[i for i in range(50) if i not in missing],leaves
print('absent puzzle indices',missing,flush=True)
s=Path('../src/overlay002/func_ov002_0229a19c.c').read_text()
s=s[s.index('int func_ov002_0229a19c('):].replace('func_ov002_0229a19c','eur_init')
for addr,name in [('0400','host_io'),('0700','host_oam'),('0500','host_palette'),('0680','host_vram')]:
    s=re.sub(r'0x'+addr+r'(\w{4})','('+name+r'+0x\1)',s)
s=s.replace('CardData_SetWork((int)&data_ov002_022d0f3c)','CardData_SetWork(&duelCardWork)')
s=s.replace('MonsterPicture_SetWork((int)&data_ov002_022d0f78)','MonsterPicture_SetWork(&duelPictureIndex)')
s=s.replace('VBlank_SetCallback','pc_geometry_begin();\n    VBlank_SetCallback')
template=Path(__file__).with_suffix('.inc').read_text().replace('/* EUR */',s)
import json
template=template.replace('/* MISSING */',','.join(str(int(i in missing)) for i in range(50)))
template=template.replace('/* TABLE */',','.join(map(json.dumps,names)))

with tempfile.TemporaryDirectory() as tmp:
    test=Path(tmp)/'cycle.c'
    test.write_text(template)
    for target,compiler in [('host','cc'),('win64',os.environ['WINCC'])]:
        cc=shlex.split(compiler)+'-DGX_DIRECT -std=c11 -O2 -Wall -Wextra -Werror -fno-strict-aliasing -iquote ../include -I. -Ipc -I../include -I../libs/nitro/include'.split()
        for unit in ['duel_start','duel_video']:
            sp.run(cc+['-c','pc/'+unit+'.c','-o',Path(tmp)/'full.o'],check=True)
        exe=Path(tmp)/(target+'.exe')
        sp.run(cc+[test,f'build/direct/{target}/libgxpc.a','-lm','-o',exe],check=True)
        win=target=='win64'
        prefix='Z:' if win else ''
        paths=[Path(tmp)/(target+str(i)) for i in range(2)]
        for i,path in enumerate(paths):
            sp.run((['wine'] if win else [])+[exe,prefix+rom,str(i),prefix+str(path)],cwd='build/solo',check=True)
        if not filecmp.cmp(*paths,shallow=False):
            raise ValueError('video replay differs')
        print(target,'video traces agree',flush=True)
