"""Run from native with the EUR image and WINCC."""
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

import sys,struct
sys.path.insert(0,str(Path.cwd()))
from overlay_data import overlay
base,data=overlay(Path(sys.argv[1]).read_bytes(),2)
for addr,word in [(0x21e1164,0xe59d0010),(0x21e11c4,0xe58d1010),(0x21e1300,0xe59d2010),
                  (0x21e13a0,0xe59d1010),(0x221931c,0xe59d8004),(0x22193c4,0xe58d8004),
                  (0x2219420,0xe59d1004)]:
    assert struct.unpack_from('<I',data,addr-base)[0]==word
units=['resolve/Ov002_ResolveMagicalHats','trial/Ov002_QueueSendDeckTop']
a=body('../src/overlay002/Ov002_ResolveMagicalHats.c','Ov002_ResolveMagicalHats')
a=a.replace('Ov002_ResolveMagicalHats','eur_hats').replace('struct Ent entry;','struct Ent entry; memcpy(&entry,&seed,4);')
s=Path('../src/overlay002/Ov002_QueueSendDeckTop.c').read_text()
b=s[s.index('void Ov002_QueueSendDeckTop'):].replace('Ov002_QueueSendDeckTop','eur_deck')
b=b.replace('struct Cmd cmd;', 'struct Cmd cmd; memcpy(&cmd,&seed,4);')
b=b.replace('(player << 31)','((u32)player << 31)').replace('case 0x16f9:', '/* fall through */\n            case 0x16f9:').replace('case 0x1185:', '/* fall through */\n            case 0x1185:')
src=Path(__file__).with_suffix('.inc').read_text()
pair(src.replace('/* SOURCES */',a+b),[])
