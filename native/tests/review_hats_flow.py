"""Run from native with the EUR image and WINCC."""
from pathlib import Path
import os, shlex, struct, subprocess as sp, sys, tempfile

sys.path.insert(0,str(Path.cwd()))
from overlay_data import overlay
from prepare import read_file
rom=Path(sys.argv[1]).resolve()
image=rom.read_bytes()
base,data=overlay(image,2)
rows=list(struct.iter_unpack('<6I',data[0x22c357c-base:0x22c357c-base+812*24]))
assert [r for r in rows if r[0] in (0x140f,0x192e)]==[
    (0x140f,0x221d864,0x21ecf60,0x2202f78,0,0x2240870),
    (0x192e,0x2233504,0x21f22e8,0x220b1dc,0,0x2244404)]
ai=struct.iter_unpack('<II',data[0x22c89a0-base:0x22c89a0-base+202*8])
assert [r for r in ai if r[0] in (0x140f,0x192e)]==[(0x140f,0x229110c),(0x192e,0x228ac50)]
assert [r[1:4] for r in rows if r[0]==0x1362]==[(0x2218fa8,0x21ebddc,0x2202030)]
indices=struct.unpack('<3040H',read_file(image,'bin/CARD_IntID.bin'))
assert all(indices[i-4000] for i in [0x1362,0x135d,0xfa7,0x1460,0x1318,0x148d,0x11d8,0x106d,0x140f,0x192e])

menu=Path('pc/menu/update.c').read_text()
actions=menu[menu.index('static void remove_rank'):menu.index('static void finish')]
actions+=menu[menu.index('static void toggle'):menu.index('void func_ov002_022a215c')]
eur=Path('../src/overlay002/Ov002_ResolveMagicalHats.c').read_text()
assert 'u32 rest:14;' in eur and eur.count('struct Ent entry;')==1
eur=eur.replace('Ov002_ResolveMagicalHats','eur_hats').replace(
    'struct Ent entry;', 'extern unsigned residue; struct Ent entry={.rest=residue};')
eur+='\n#include "resolve/adapter.h"\nGX_CONTEXT_FLAG(eur_hats)\n'
units=['resolve/Ov002_ResolveMagicalHats','menu/update','open_list','list_ai','links/func_ov002_021afffc']
units+=['links/activate_reaction','chain','resolve_chain','resolve/Ov002_ResolveDDTrapHole',
        'resolve/Ov002_ResolveShadowOfEyes','replies/Ov002_AiRepliesWithDDTrapHole']
with tempfile.TemporaryDirectory() as tmp:
    path=Path(tmp)/'eur.c'
    path.write_text(eur)
    test=Path(tmp)/'hats.c'
    test.write_text(Path(__file__).with_suffix('.inc').read_text().replace('/* MENU */',actions))
    for target,compiler in [('host','cc'),('win64',os.environ['WINCC'])]:
        cc=shlex.split(compiler)+'-DGX_DIRECT -std=c11 -O2 -Wall -Wextra -Werror -fno-strict-aliasing -I. -Ipc -I../include -I../libs/nitro/include'.split()
        for unit in units:
            sp.run(cc+['-c','pc/'+unit+'.c','-o',Path(tmp)/'unit.o'],check=True)
        exe=Path(tmp)/(target+'.exe')
        sp.run(cc+[test,path,f'build/direct/{target}/libgxpc.a','-lm','-o',exe],check=True)
        win=target=='win64'
        sp.run((['wine'] if win else [])+[exe,('Z:' if win else '')+str(rom)],cwd='build/solo',check=True)
