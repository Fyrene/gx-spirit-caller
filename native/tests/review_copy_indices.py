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
tree=read_file(Path(rom).read_bytes(),'DataRoom/puzzletree.bin',ignore_case=True)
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
pair(src.replace('/* SETUP */',ref).replace('/* IDS */',','.join(map(str,ids))),[])
