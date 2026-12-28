"""Run from native with the EUR image argument and WINCC."""
from pathlib import Path
import os, shlex, subprocess as sp, sys, tempfile
rom=str(Path(sys.argv[1]).resolve())
template=Path(__file__).with_suffix('.inc').read_text()
for prefix,path in [('eur','../src/overlay012/ov012_room.c'),('pc','pc/ov012_room.c')]:
    source=Path(path).read_text()
    for ret,name in [('void','ReadInput'),('int','UpdateRoom')]:
        start=source.index(ret+' Ov012_'+name+'(')
        code=source[start:source.index('\n}',start)+2].replace('Ov012_'+name,prefix+'_'+name)
        if prefix=='eur':
            code=code.replace('NextObjects nextObjects = gOv012_NextObjects;', '/* one-based EUR lookup */')
            code=code.replace('(nextObjects.next - 1)', 'rows')
            code=code.replace('SysWork_GetStoryEvent()->script', 'oldCode')
            code=code.replace('OS_SPrintf(path, gOv012_PathNoSleepYet);','literal(path,gOv012_PathNoSleepYet);')
            code=code.replace('i < (u32)BUTTONS','(u32)i < (u32)BUTTONS')
        template=template.replace('/* '+prefix+'_'+name+' */',code)
with tempfile.TemporaryDirectory() as tmp:
    test=Path(tmp)/'room.c'
    test.write_text(template)
    for target,compiler in [('host','cc'),('win64',os.environ['WINCC'])]:
        cc=shlex.split(compiler)+'-DGX_DIRECT -std=c11 -O2 -Wall -Wextra -Werror -fno-strict-aliasing -I. -Ipc -I../include -I../libs/nitro/include'.split()
        sp.run(cc+['-c','pc/ov012_room.c','-o',Path(tmp)/'full.o'],check=True)
        exe=Path(tmp)/(target+'.exe')
        sp.run(cc+[test,f'build/direct/{target}/libgxpc.a','-lm','-o',exe],check=True)
        win=target=='win64'
        sp.run((['wine'] if win else [])+[exe,('Z:' if win else '')+rom],cwd='build/solo',check=True)
