"""Run from native with WINCC. Only local summon phases 0 through 2."""
from pathlib import Path
import os, shlex, subprocess as sp, tempfile

eur = Path('../src/overlay002')
pc = Path('pc')
resolve = 'func_ov002_0222831c.c'
summon = 'func_ov002_02278780.c'
setup = eur/'func_ov002_0227ac64.c'
units = [pc/'resolve'/resolve, pc/'links'/summon, pc/'find_card.c', setup]
fixture = Path(__file__).with_suffix('.inc').read_text()
for tag, resolver, phase, lookup in [
        ('eur', eur/resolve, eur/summon, eur/'Ov002_FindCard.c'),
        ('pc', units[0], units[1], units[2])]:
    code = phase.read_text()
    code = code[code.index('static inline u32 encode'):code.index('case 8:')]
    code = code.replace('int send;', '').replace('struct Packed packed;', '')
    code = code.replace('SummonPacket packed = {0};', '').replace('u32 command;', '')
    code = code.replace('data_ov002_022cd318.phase', 'S.phase').replace('(int)s->list','s->list')
    code += 'default: abort(); }}\n'
    find = lookup.read_text().replace('int p, j;', 'int p; unsigned j;')
    find = find.replace('card->index*2+', 'card->index*2u+')
    start = resolver.read_text().split('#include "adapter.h"')[0]
    start = start.replace('unsigned int val =', 'int val =')
    # Use the shared setup body with the resolver's pointer type and a copied word.
    init = setup.read_text().replace('extern int Ov002_FindCard(u32 key);','')
    init = init.replace('struct Record *b, int c, int d, u32 e) {',
                        'void *source, int c, int d, int e) { struct Record value, *b=&value; memcpy(b,source,sizeof value);')
    source = fixture.replace('/* LOOKUP */',find).replace('/* START */',start+init).replace('/* STEP */',code)
    with tempfile.TemporaryDirectory() as tmp:
        test = Path(tmp)/'origin.c'
        test.write_text(source)
        for target, compiler in [('host','cc'),('win64',os.environ['WINCC'])]:
            cc = shlex.split(compiler) + ('-DGX_DIRECT -std=c11 -O2 -Wall -Wextra -Werror '
                '-fno-strict-aliasing -I. -Ipc -I../include -I../libs/nitro/include').split()
            if tag == 'pc':
                for unit in units:
                    sp.run(cc+['-c',unit,'-o',Path(tmp)/'unit.o'],check=True)
            exe = Path(tmp)/(target+'.exe')
            sp.run(cc+[test,'-o',exe],check=True)
            print(tag,target,flush=True)
            sp.run((['wine'] if target=='win64' else [])+[exe],check=True)
