"""From native, with WINCC and the EUR image argument."""
from pathlib import Path
import os, shlex, subprocess as sp, sys, tempfile

rom = str(Path(sys.argv[1]).resolve())
template = Path(__file__).with_suffix('.inc').read_text()
def extract(path, start, end):
    s=Path('../src/'+path+'.c').read_text()
    i=s.index(start)
    return s[i:s.index(end,i)+len(end)]

sprite=extract('main/SpriteList_AddAnimation','typedef struct {','} Sprite;')
template=template.replace('/* Sprite */',sprite.replace('} Sprite;', '} EurSprite;'))
radar=extract('overlay011/ov011_radar','void Ov011_AddRadarSprites','\n}')
radar=radar.replace('Ov011_AddRadarSprites','eur_radar').replace('SpriteList_AddAnimation(', 'emit(')
template=template.replace('/* Radar */',radar.replace('    CellAnimation *sprite','    (void)matrix;\n    CellAnimation *sprite'))
for name in ['FreeGroups','FreeIfGroup']:
    code=extract('main/Memory_'+name,'void Memory_'+name+'(', '\n}')
    code=code.replace('data_02104f1c','arena').replace('NNS_FndFreeToExpHeap','drop')
    code=code.replace('func_0207d320','visit').replace('Memory_FreeGroups','eur_free')
    template=template.replace('/* '+name+' */',code)
with tempfile.TemporaryDirectory() as tmp:
    test = Path(tmp)/'menu.c'
    test.write_text(template)
    for target, compiler in [('host','cc'),('win64',os.environ['WINCC'])]:
        cc = shlex.split(compiler) + '-DGX_DIRECT -std=c11 -O2 -Wall -Wextra -Werror -fno-strict-aliasing -I. -Ipc -I../include -I../libs/nitro/include'.split()
        for unit in ["pc/ov011_radar.c","pc/janken/entry.c"]:
            sp.run(cc+['-c',unit,'-o',Path(tmp)/'unit.o'],check=True)
        exe=Path(tmp)/(target+'.exe')
        sp.run(cc+[test,f'build/direct/{target}/libgxpc.a','-lm','-o',exe],check=True)
        win=target=='win64'
        sp.run((['wine'] if win else [])+[exe,('Z:' if win else '')+rom],cwd='build/solo',check=True)
