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
            sp.run((['wine'] if target=='win64' else [])+[exe,('Z:' if target=='win64' else '')+rom],cwd='build/solo',check=True)

import sys,struct
sys.path.insert(0,str(Path.cwd()))
from prepare import read_file
rom=str(Path(sys.argv[1]).resolve())
from overlay_data import overlay
image=Path(rom).read_bytes()
assert len(read_file(image,'bin/CARD_IntID.bin',ignore_case=True))==2*(7040-4000)
start,ov=overlay(image,2)
def words(addr,n):
    return struct.unpack_from('<%dI'%n,ov,addr-start)
# r4 = index, r2 = r4 << 2, ldrh r1,[r1,r2], low 13 bits.
assert words(0x021ae4c4,7)==(0xe1a04001,0xe59f1040,0xe1a02104,0xe19110b2,
                           0xe1a05000,0xe1a00981,0xe1a009a0)
assert words(0x021ae510,1)==(0x022d0250,)
assert words(0x021ae4f8,3)==(0xe1a03004,0xe3a00031,0xe3a01001)
calls=set()
for line in Path('../config/eur/arm9/overlays/ov002/relocs.txt').read_text().splitlines():
    if 'to:0x021ae4bc ' in line:
        a=int(line.split()[0].split(':')[1],16)
        assert words(a,1)==(0xeb000000|(((0x021ae4bc-a-8)//4)&0xffffff),)
        calls.add(a)
triggers={0x21f4bb0,0x21f5118,0x21f8924,0x21f8b88,0x21f9510,0x21f9524,
          0x21fb794,0x221273c,0x22185cc,0x22185e4,0x2230e38}
for a in triggers:
    assert words(a-4,1)==(0xe1a01ba1,) # lsr r1,r1,#23
selection={0x22724ec,0x2272afc,0x22743b4,0x227452c}
for a in selection:
    assert 0xe1a01ba2 in words(a-8,2)
find={0x22296a8,0x2264c08,0x226a03c,0x226a1fc,0x22727a4}
for a in find:
    assert words(a-12,2)==(0xeb000000|(((0x021b97d4-a+4)//4)&0xffffff),0xe1a01000)
assert words(0x2236b1c-24,5)==(0xe1a00100,0xe1a00c20,0xe1a01901,0xe1a00080,0xe0801fa1)
assert words(0x22420a0-8,1)==(0xe1a01004,)
assert calls==triggers|selection|find|{0x2236b1c,0x22420a0}
battle=(Path('../src/overlay002')/'Ov002_ResolveBattleDestruction.c').read_text()
for player,obj in [('other','oa'),('side','ob')]:
    assert f'Ov002_AddPlayerEffect({player},0x1415,1,(u16)({obj}->index*2+{obj}->side))' in battle
tree=read_file(image,'DataRoom/puzzletree.bin',ignore_case=True)
ids=sorted(set(r[4]&65535 for r in struct.iter_unpack('<7i',tree[40:]) if not r[3]))
assert len(ids)==45
units=['func_ov002_021ba834','puzzle_line','commands/show_prompt','duel_trigger']
base=Path('../src/overlay002')
ref=(base/'func_ov002_021ba834.c').read_text().replace('func_ov002_021ba834','eur_setup')
src=Path(__file__).with_suffix('.inc').read_text()
prompt='func_ov002_021ae4bc'
orig=body(base/(prompt+'.c'),prompt).replace(prompt,'eur_prompt')
orig=orig.replace('int result','const char *result').replace('Ov002_FormatText(buf, self, result);','pc_expand_text(buf,DialogText_Get(self),"%s",result);')
orig=orig.replace('return func_ov002_0229ade0(0x31, 1, (int)buf, idx);','observe(1,buf,idx);return 1;')
pc=body('pc/commands/show_prompt.c',prompt).replace(prompt,'pc_prompt').replace('pc_show_prompt_text','observe')
src=src.replace('/* PROMPTS */',orig+pc)
src=src.replace('/* REAL PROMPT */',pc.replace('pc_prompt','linked_prompt'))
pair(src.replace('/* SETUP */',ref).replace('/* IDS */',','.join(map(str,ids))),[])
