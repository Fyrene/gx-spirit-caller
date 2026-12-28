"""Run from native with the EUR image and WINCC."""
from pathlib import Path
import os, shlex, subprocess as sp, tempfile

def body(path, name):
    s=Path(path).read_text()
    i=s.index('int '+name+'(')
    return s[i:s.index('\n}',i)+2]+'\n'

def pair(source, flags, rom=None):
    with tempfile.TemporaryDirectory() as tmp:
        test=Path(tmp)/'pair.c'
        test.write_text(source)
        for target,compiler in [('host','cc'),('win64',os.environ['WINCC'])]:
            cc=shlex.split(compiler)+flags+'-DGX_DIRECT -std=c11 -O2 -Wall -Wextra -Werror -fno-strict-aliasing -I. -Ipc -I../include -I../libs/nitro/include'.split()
            for unit in units: sp.run(cc+["-c","pc/"+unit+".c","-o",Path(tmp)/"unit.o"],check=True)
            exe=Path(tmp)/(target+'.exe')
            sp.run(cc+[test,f'build/direct/{target}/libgxpc.a','-lm','-o',exe],check=True)
            win=target=='win64'
            args=[('Z:' if win else '')+rom] if rom else []
            sp.run((['wine'] if win else [])+[exe]+args,cwd='build/solo' if rom else None,check=True)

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

# Compare the two prompt implementations with synthetic labels, and
# exercise the linked local trigger checks and promotion against EUR data.
msg=Path('../src/overlay002/func_ov002_022461d8.c').read_text()
msg=msg[msg.index('typedef union'):].replace('func_ov002_022461d8','eur_prompt')
msg=msg.replace('data_ov002_022ce288','((unsigned char *)&E)').replace('*(int *)(data_ov002_022d016c+0xcec)','D.turnPlayer')
msg=msg.replace('gOv002_Battle','battle').replace('(unsigned int)data_ov002_022cacbc','999')
msg=msg.replace('func_ov002_0229cd88','put').replace('func_ov002_0229cdb8','append')
port=Path('pc/reaction_text.c').read_text()
port=port[port.index('static int prompt_id'):].replace('DialogText_Get','label').replace('pc_reaction_prompt','native_prompt')
src=Path(__file__).with_name('review_departure_consumers.inc').read_text()
ids=[int(x,16) for x in src.split('ids[]={')[1].split('}')[0].split(',')]
rows=[struct.unpack_from('<6I',data,0x22be1ac+24*i-base) for i in range(193)]
assert len(set(ids))==11
resolve=[0x2211934,0x22287c4,0x22287c4,0x2211b38,0x2210104,0x2211b38,
         0x221baa4,0x2229a40,0x2210104,0x2211b64,0x221c9a4]
starts={0x13e3:0x21facbc,0x17c5:0x21f93a0,0x19fe:0x21fb138}
for card_id,handler in zip(ids,resolve,strict=True):
    assert [(r[1],r[4],r[5]) for r in rows if r[0]==card_id]==[
        (handler,starts.get(card_id,0),0x223f684 if card_id==0x13e3 else 0)]
    assert [r[2:4] for r in rows if r[0]==card_id]==[(0x021e8a18 if card_id==0x13e3 else 0,0)]
pair(src.replace('/* PROMPTS */',msg+port),[],str(Path(sys.argv[1]).resolve()))
