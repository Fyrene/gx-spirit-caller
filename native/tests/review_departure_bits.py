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
a=a.replace('(struct Node *)self', '(PcTrigger *)self').replace(
    'Ov002_TryChangePosition(self,', 'Ov002_TryChangePosition((PcTrigger *)self,')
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

# Check which producers exist in the EUR deck domain and the two
# responding trap rows (resolve, fit, activate, start, choose).
from prepare import read_file
image=Path(sys.argv[1]).read_bytes()
indices=struct.unpack('<3040H',read_file(image,'bin/CARD_IntID.bin'))
present=[key for key in ids if indices[key-4000]]
assert present==[0x106d,0x1653,0x12a2,0x1309,0x13e3,0x19fe]
prop={a&8191 for a,_ in struct.iter_unpack('<II',read_file(image,'bin/CARD_Prop.bin'))}
assert prop.intersection(ids)==set(present) and {0x1849,0x12ff}<=prop
traps=[struct.unpack_from('<6I',data,0x22c357c+24*i-base) for i in range(812)]
assert [r for r in traps if r[0] in (0x1849,0x12ff)]==[
    (0x12ff,0x22101c4,0,0x2200908,0x21f49d0,0),
    (0x1849,0x22304d4,0,0x2209940,0x21f4a00,0)]
units=['links/activate_reaction','card_action','resolve/func_ov002_022304d4',
       'resolve/func_ov002_022101c4','request/func_ov002_0226b400']
src=Path(__file__).with_name('review_deck_replies.inc').read_text()
pair(src.replace('/* CATALOG */',','.join(map(str,present))),[],str(Path(sys.argv[1]).resolve()))

# Compare mixed slot reactions through target registration and resolution.
assert [r[:4] for r in traps if r[0] in (0x1362,0x140f,0x192e)]==[
    (0x1362,0x2218fa8,0x21ebddc,0x2202030),
    (0x140f,0x221d864,0x21ecf60,0x2202f78),
    (0x192e,0x2233504,0x21f22e8,0x220b1dc)]
units=['links/activate_reaction','resolve/Ov002_ResolveMagicalHats']
for trap in ['ShadowOfEyes','DDTrapHole']:
    units.extend(['activate/Ov002_CanActivate'+trap,'fits/Ov002_FitsSlot'+trap,
                  'resolve/Ov002_Resolve'+trap])
pair(Path(__file__).with_name('review_hats_replies.c').read_text(),[],str(Path(sys.argv[1]).resolve()))

# Independent checks on the EUR slot tests and reply table. Both slot
# tests compare (word<<22)>>31 and (word<<18)>>28. The AI also has
# a separate side XOR bit 16 test.
assert [(r[0],r[2]) for r in traps if r[0] in (0x12cd,0x16e0)]==[
    (0x12cd,0x21eae2c),(0x16e0,0x21efb38)]
def words(addr,n):
    return struct.unpack_from(f'<{n}I',data,addr-base)
for addr in (0x21eaef0,0x21efbf0):
    assert words(addr,5)==(0xe5960000,0xe1a01b00,0xe1550fa1,0x01a00900,0x01540e20)
assert words(0x2287834,12)==(
    0xe1da10b2,0xe5990000,0xe1a01f81,0xe1a02b00,0xe1a01fa1,0xe1510fa2,
    0xe1a01fa2,0x0a000025,0xe2012001,0xe0236492,0xe1a00900,0xe1a02e20)
assert words(0x2287980,8)==(
    0xe5942000,0xe1d030b2,0xe1a01782,0xe1a02b02,0xe1a01fa1,0xe1a03f83,0xe0211fa2,0xe1510fa3)
replies=[words(0x22c89a0+8*i,2) for i in range(202)]
assert [(i,key,fn) for i,(key,fn) in enumerate(replies)
        if fn in (0x228791c,0x228abd8,0x22877f0)]==[
    (32,0x1a38,0x228791c),(33,0x1517,0x228791c),(34,0x1932,0x228791c),
    (35,0x1300,0x228791c),(36,0x12fd,0x228abd8),(45,0x12cd,0x22877f0),
    (46,0x16e0,0x228791c),(47,0x1518,0x228791c)]
units=['replies/candidate','fits/func_ov002_021eae2c','fits/Ov002_FitsSlotChainDisappearance',
       'replies/func_ov002_0228791c','replies/Ov002_AiRepliesWithChainDestruction',
       'replies/Ov002_AiRepliesWithSolemnJudgment']
pair(Path(__file__).with_name('review_departure_ai.c').read_text(),[],str(Path(sys.argv[1]).resolve()))
