"""From native/, run with WINCC set to the Win64 compiler command."""
import os
from pathlib import Path
import shlex
import subprocess
import tempfile

flags = '-DGX_DIRECT -std=c11 -O2 -Wall -Wextra -Werror -fno-strict-aliasing -I. -Ipc -I../include -I../libs/nitro/include'.split()
for family, number in [('shop', '008'), ('credits', '021')]:
    name = f'Ov{number}_DealCards'
    source = Path(f'../src/overlay{number}/{name}.c').read_text()
    options = ['-iquote', 'pc/' + family]
    if family == 'shop':
        # The EUR byte displacement is measured from the shop base.
        source = source.replace('PackShop *shop;', 'unsigned char *shop;').replace(
            '(PackShop *)((Pack *)&gOv008_Shop + row)', '(unsigned char *)&gOv008_Shop + row * 0x34').replace(
            'shop->packs[0]', '(*(Pack *)(shop + 0x10))').replace('/* As the first three. */', '/* fall through */')
    else:
        options += '-include pc/list/game/ov005_local.h -include pc/display_regs.h'.split()
        # Walk the enclosing array as bytes, preserving the original stride.
        source = source.replace('path = game->paths[0]', 'path = (char *)&game->paths').replace('(int)path', 'path')
    with tempfile.TemporaryDirectory() as tmp:
        ref = Path(tmp) / 'eur.c'
        ref.write_text(source.replace('int '+name+'(', 'int eur_draw(').replace('void '+name+'(', 'void eur_draw('))
        for target, compiler in [('host', 'cc'), ('win64', os.environ['WINCC'])]:
            exe = Path(tmp) / (target + '.exe')
            subprocess.run([*shlex.split(compiler), *flags, *options, ref,
                            f'pc/{family}/{name}.c', f'tests/review_draw_{family}.c',
                            '-o', exe], check=True)
            subprocess.run((['wine'] if target == 'win64' else []) + [exe], check=True)
