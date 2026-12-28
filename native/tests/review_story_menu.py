"""From native, with WINCC and the EUR image argument."""
from pathlib import Path
import os, shlex, subprocess as sp, sys, tempfile

rom = str(Path(sys.argv[1]).resolve())
template = Path(__file__).with_suffix('.inc').read_text()
units = ['DrawMenu','UpdateButton','WriteBackgroundFilePath']
for unit in units:
    name = 'Ov000_'+unit
    ref = Path('../src/overlay000',name+'.c').read_text()
    ref = ref[ref.index('void '+name):].replace('void '+name, 'void eur_'+unit)
    if unit=='DrawMenu':
        ref = ref.replace('int memory;', 'uintptr_t memory;').replace('int address;', 'uintptr_t address;')
        ref = ref.replace('(int)Layer_GetTiles','(uintptr_t)Layer_GetTiles').replace('i < window->size + 2','i < window->size + 2u')
    if unit=='UpdateButton':
        # The bounded sums are non-negative and the comparison converts them to u32.
        ref = ref.replace('button->x + button->width','button->x + (unsigned)button->width')
        ref = ref.replace('button->y + height','button->y + (unsigned)height')
    if unit=='WriteBackgroundFilePath':
        ref = ref.replace('OS_SPrintf(path, gOv000_BlackBackground);','literal(path, gOv000_BlackBackground);')
    template = template.replace('/* '+unit+' */',ref)
with tempfile.TemporaryDirectory() as tmp:
    test = Path(tmp)/'menu.c'
    test.write_text(template)
    for target, compiler in [('host','cc'),('win64',os.environ['WINCC'])]:
        cc = shlex.split(compiler) + '-DGX_DIRECT -std=c11 -O2 -Wall -Wextra -Werror -fno-strict-aliasing -I. -Ipc -I../include -I../libs/nitro/include'.split()
        for unit in units:
            sp.run(cc+['-c','pc/Ov000_'+unit+'.c','-o',Path(tmp)/'unit.o'],check=True)
        exe=Path(tmp)/(target+'.exe')
        sp.run(cc+[test,f'build/direct/{target}/libgxpc.a','-lm','-o',exe],check=True)
        win=target=='win64'
        sp.run((['wine'] if win else [])+[exe,('Z:' if win else '')+rom],cwd='build/solo',check=True)
