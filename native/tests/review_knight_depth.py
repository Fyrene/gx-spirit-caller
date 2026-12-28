"""Run from native with the EUR image and WINCC."""
from pathlib import Path
import os, shlex, subprocess as sp, tempfile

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
