"""Run from native with the EUR image argument and WINCC."""
from pathlib import Path
import filecmp, os, shlex, subprocess as sp, sys, tempfile
rom=str(Path(sys.argv[1]).resolve())
src=Path('../src/overlay005/Ov005_OpenDialog.c').read_text()
src=src.replace('int Ov005_OpenDialog(', 'int eur_open(')
src=src.replace('int tiles;', 'char *tiles;').replace('(int)Vram_GetBankBaseCD()', '(char *)Vram_GetBankBaseCD()')
src=src.replace('OS_SPrintf(string, GameText_Get(TEXT_OK));','OS_SPrintf(string, "%s", GameText_Get(TEXT_OK));')
template=Path(__file__).with_suffix('.inc').read_text().replace('/* EUR */',src)

with tempfile.TemporaryDirectory() as tmp:
    test=Path(tmp)/'cycle.c'
    test.write_text(template)
    for target,compiler in [('host','cc'),('win64',os.environ['WINCC'])]:
        cc=shlex.split(compiler)+'-DGX_DIRECT -std=c11 -O2 -Wall -Wextra -Werror -fno-strict-aliasing -iquote ../include -I. -Ipc -I../include -I../libs/nitro/include'.split()
        sp.run(cc+['-c','pc/creation/Ov005_OpenDialog.c','-o',Path(tmp)/'full.o'],check=True)
        exe=Path(tmp)/(target+'.exe')
        sp.run(cc+[test,f'build/direct/{target}/libgxpc.a','-lm','-o',exe],check=True)
        win=target=='win64'
        prefix='Z:' if win else ''
        paths=[Path(tmp)/(target+str(i)) for i in range(2)]
        for i,path in enumerate(paths):
            sp.run((['wine'] if win else [])+[exe,prefix+rom,str(i),prefix+str(path)],cwd='build/solo',check=True)
        if not filecmp.cmp(*paths,shallow=False):
            raise ValueError('dialog replay differs')
        print(target,'dialog traces agree',flush=True)
