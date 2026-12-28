"""Run from native with the EUR image argument and WINCC. No story handlers run."""
from pathlib import Path
import os, re, shlex, struct, subprocess as sp, sys, tempfile
sys.path.insert(0,str(Path.cwd()))
from overlay_data import overlay
from prepare import read_file
image=Path(sys.argv[1]).read_bytes()
base,ov=overlay(image,0)
names=read_file(image,'BSC',listing=True,ignore_case=True)
names=[n for n in names if n.lower().endswith('.bysc')]
assert len(names)==1137
used=set()
calls=bytearray()
for name in names:
    assert name.lower().endswith('.bysc')
    for op,a,b in struct.iter_unpack('<iii',read_file(image,'BSC/'+name)):
        if op not in (5,6):
            continue
        assert 0<b<54 and struct.unpack_from('<I',ov,0x21b68ec-base+4*b)[0]
        argc=struct.unpack_from('<I',ov,0x21b6ac4-base+260*b)[0]
        used.add(b)
        calls.extend((op,b,argc))
providers=Path('pc/story_commands.c').read_text().split('static const StoryCommand calls[COMMANDS] = {')[1].split('};')[0]
assert {int(i) for i in re.findall(r'\[(\d+)\]\s*=',providers)}==used
print(len(names),'scripts,',len(calls)//3,'calls,',len(used),'command IDs',flush=True)
eur=Path('../src/overlay000/Ov000_StepScript.c').read_text().replace('Ov000_StepScript','eur_step')
eur=eur.replace('data_ov000_021b6ac4[instruction.b].argumentCount','arity').replace('gOv000_CommandNames[instruction.b].argumentCount','arity')
template=Path(__file__).with_suffix('.inc').read_text().replace('/* EUR */',eur)
with tempfile.TemporaryDirectory() as tmp:
    data=Path(tmp)/'calls'
    data.write_bytes(calls)
    test=Path(tmp)/'vm.c'
    test.write_text(template)
    for target,compiler in [('host','cc'),('win64',os.environ['WINCC'])]:
        cc=shlex.split(compiler)+'-DGX_DIRECT -std=c11 -O2 -Wall -Wextra -Werror -fno-strict-aliasing -I. -Ipc -I../include -I../libs/nitro/include'.split()
        sp.run(cc+['-c','pc/Ov000_StepScript.c','-o',Path(tmp)/'full.o'],check=True)
        exe=Path(tmp)/(target+'.exe')
        sp.run(cc+[test,f'build/direct/{target}/libgxpc.a','-lm','-o',exe],check=True)
        win=target=='win64'
        sp.run((['wine'] if win else [])+[exe,('Z:' if win else '')+str(data)],check=True)
