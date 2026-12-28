"""Run from native with WINCC. Rebuild only the changed archive member."""
from pathlib import Path
import os, shlex, shutil, subprocess as sp, tempfile

with tempfile.TemporaryDirectory() as tmp:
    for target, compiler in [('host','cc'),('win64',os.environ['WINCC'])]:
        cc = shlex.split(compiler) + (
            '-DGX_DIRECT -std=c11 -O2 -Wall -Wextra -Werror -fno-strict-aliasing '
            '-I. -Ipc -I../include -I../libs/nitro/include').split()
        lib = Path(tmp)/'libgxpc.a'
        shutil.copyfile(f'build/direct/{target}/libgxpc.a', lib)
        obj = Path(tmp)/'slot_selection.o'
        sp.run(cc+['-c','pc/links/slot_selection.c','-o',obj], check=True)
        sp.run(['ar','rcs',lib,obj], check=True)
        exe = Path(tmp)/(target+'.exe')
        sp.run(cc+['-x','c',Path(__file__).with_suffix('.inc'),'-x','none',lib,'-lm','-o',exe],check=True)
        sp.run((['wine'] if target=='win64' else [])+[exe],check=True)
