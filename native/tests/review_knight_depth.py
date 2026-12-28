"""Run from native with the EUR image and WINCC."""
from pathlib import Path
import os, shlex, subprocess as sp, tempfile

def pair(source, flags, power=None):
    with tempfile.TemporaryDirectory() as tmp:
        test=Path(tmp)/'pair.c'
        test.write_text(source)
        extra=[]
        if power:
            unit=Path(tmp)/'power.c'
            unit.write_text(power)
            extra.append(unit)
            pc=Path(tmp)/"pc_power.c"
            pc.write_text('#define pc_call_Ov002_ResolveCollectedPower pc_power\n#include "resolve/Ov002_ResolveCollectedPower.c"\n')
            extra.append(pc)
        for target,compiler in [('host','cc'),('win64',os.environ['WINCC'])]:
            cc=shlex.split(compiler)+flags+'-DGX_DIRECT -std=c11 -O2 -Wall -Wextra -Werror -fno-strict-aliasing -I. -Ipc -I../include -I../libs/nitro/include'.split()
            for unit in units: sp.run(cc+["-c","pc/"+unit+".c","-o",Path(tmp)/"unit.o"],check=True)
            exe=Path(tmp)/(target+'.exe')
            sp.run(cc+extra+[test,f'build/direct/{target}/libgxpc.a','-lm','-o',exe],check=True)
            sp.run((['wine'] if target=='win64' else [])+[exe,('Z:' if target=='win64' else '')+rom],cwd='build/solo',check=True)

import sys
rom=str(Path(sys.argv[1]).resolve())
units=['chain','duel_trigger','activate/Ov002_CanActivateSkullDescoveryKnight']
def phase(path,name):
    text=Path(path).read_text()
    part=text[text.index(' case 11:'):text.index(' case 12:')]
    part=part.replace('D(0xcec)','data_ov002_022cf16c.turnPlayer')
    part=part.replace('S.state','events->chain_step').replace('S.f67c','events->reactions.reserved').replace('S.f68c','events->reactions.result')
    return ('static int '+name+'(LegacyEvents *events){int i,count=events->secondary_count;'
            'PcTrigger *last=&events->entries[31+count];switch(events->chain_step){'
            +part+'break;} return 0;}\n')
steps=phase('../src/overlay002/func_ov002_021e3dac.c','original')+phase('pc/chain.c','current')
pair(Path(__file__).with_suffix('.inc').read_text().replace('/* STEPS */',steps),[])

# Resume after a local answer through the production builder entry.
units=['links/local','chain_response','links/place_spell','card_action','links/activate_reaction']
pair(Path(__file__).with_name('review_build_accept.inc').read_text(),[])

# Compare the two step-11 scans after producing real primary records.
import struct
sys.path.insert(0,str(Path.cwd()))
from overlay_data import backwards,overlay
image=Path(rom).read_bytes()
off,_,base,n=struct.unpack_from('<4I',image,32)
arm=image[off:off+n]
arm=backwards(arm,n+int.from_bytes(arm[-4:],'little'))
limits=dict(struct.iter_unpack('<HH',arm[0x20be820-base:0x20be820-base+98*4]))
assert [limits.get(k,3) for k in (0x151d,0x1771,0x1309,0x12a2,0x19fe)]==[3,3,3,3,1]
base,data=overlay(image,2)
def row(start,count,key):
    return [r[1:] for r in struct.iter_unpack('<6I',data[start-base:start-base+24*count])
            if r[0]==key]
assert row(0x22c357c,812,0x151d)==[(0x22237f0,0,0x2204a68,0,0)]
assert row(0x22c08c4,477,0x1771)==[(0x222ceac,0,0x2208394,0x21f923c,0)]
assert row(0x22be1ac,193,0x19fe)==[(0x221c9a4,0,0,0x21fb138,0)]
assert [fn for key,fn in struct.iter_unpack('<II',data[0x22c89a0-base:0x22c89a0-base+202*8])
        if key==0x151d]==[0x2287f2c]
units=['chain','resolve_chain','trigger_insert','trigger_promote','ai/Card_GetDeckLimit',
       'state/func_ov002_021b0930','request/func_ov002_0226a504',
       'resolve/Ov002_ResolveFiendComedian','trial/Ov002_QueueSendDeckTop']
mill=Path(__file__).with_name('review_knight_mill.inc').read_text()
pair(mill.replace('/* STEPS */',steps),[])

# Compare the unmodified PC producer with the EUR body on the same
# complete 16-link scenario. Supply the original untouched halfword.
assert row(0x22c08c4,477,0x11d8)==[(0x2212c64,0,0x225745c,0,0)]
assert row(0x22be1ac,193,0x106d)==[(0x2211934,0,0,0,0)]
assert row(0x22be1ac,193,0x1653)==[(0x22287c4,0,0,0,0)]
assert row(0x22be1ac,193,0x13e3)==[(0x221baa4,0x21e8a18,0,0x21facbc,0x223f684)]
assert row(0x22be1ac,193,0x1309)==[(0x2211b38,0,0,0,0)]
assert row(0x22be1ac,193,0x12a2)==[(0x2210104,0,0,0,0)]
deck=Path('../src/overlay002/Ov002_QueueSendDeckTop.c').read_text()
assert 'u32 type:4; u32 rest:16;' in deck and deck.count('struct Cmd cmd;')==1
deck=deck[deck.index('void Ov002_QueueSendDeckTop'):].replace('Ov002_QueueSendDeckTop','eur_deck')
deck=deck.replace('struct Cmd cmd;', 'struct Cmd cmd = {.rest=seed[player]};')
deck=deck.replace('(player << 31)','((u32)player << 31)')
for label in ('case 0x16f9:', 'case 0x1185:'):
    deck=deck.replace(label,'/* fall through */\n            '+label)
src=Path(__file__).with_name('review_deck_lifetime.inc').read_text()
units=['resolve/Ov002_ResolveSkullDescoveryKnight','resolve/func_ov002_022304d4',
       'resolve/func_ov002_0221c9a4','resolve/func_ov002_02211b38','links/send_top',
       'resolve/Ov002_ResolvePenguinKnight','resolve/func_ov002_022287c4','resolve/func_ov002_0221baa4']
pair(src.replace('/* EUR DECK */',deck),[])

# Replay the follow-up with identical (zero) deck residue on both sides.
# Widen the original pointer path only. The illegal-target branch
# involving adjacent mask fields is not taken by this fixture.
power=Path('../src/overlay002/Ov002_ResolveCollectedPower.c').read_text()
power=power.replace('Ov002_ResolveCollectedPower(', 'eur_power(')
power=power.replace('Ov002_DestroySlots(int a','Ov002_DestroySlots(void *a')
power=power.replace('Ov002_DestroySlots((int)self','Ov002_DestroySlots(self')
power+='''
#include "resolve/adapter.h"
GX_RECORDS(eur_power, 0)
'''
units=['resolve/Ov002_ResolveCollectedPower','activate/Ov002_CanActivateCollectedPower']
extra=Path(__file__).with_name('review_deck_equip.inc').read_text()
pair(src.replace('/* EUR DECK */',deck).split('int main(')[0]+extra,[],power)
