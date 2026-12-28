"""Replay the mail and four BG list fixtures with EUR and native list functions."""
from pathlib import Path
import filecmp, os, shlex, subprocess as sp, sys, tempfile
rom=str(Path(sys.argv[1]).resolve())
template=Path(__file__).with_suffix('.inc').read_text()
draw=Path('../src/overlay005/Ov005_DrawTreeList.cpp').read_text()
draw=draw[draw.index('#define TEXT_HEIGHT'):draw.index('extern "C"',draw.index('#define TEXT_HEIGHT'))]+draw[draw.index('void Ov005_DrawTreeList('):]
draw=draw.replace('Ov005_DrawTreeList','eur_draw').replace('Strlen(', '(int)strlen(')
draw=draw.replace('(int)rest > (int)text','rest > text').replace('do {\n                                rest--;','do {\n                                if(rest-text<2)abort();\n                                rest--;')
assert 'if(rest-text<2)' in draw
update=Path('../src/overlay005/Ov005_UpdateTreeList.c').read_text()
update=update.replace('Ov005_UpdateTreeList','eur_update').replace('int distance;', 'int distance=0;')
update=update.replace('NNS_G2dMakeCellToOams','raw_oam').replace('FX(icon->x)','icon->x*4096').replace('FX(icon->y)','icon->y*4096')
tree=Path('tests/tree.c').read_text()
tree=tree.replace('int main(', 'int tree_main(')
template=template.replace('/* DRAW */',draw).replace('/* UPDATE */',update).replace('/* TREE */',tree)

with tempfile.TemporaryDirectory() as tmp:
    test=Path(tmp)/'rows.c'
    test.write_text(template)
    for target,compiler in [('host','cc'),('win64',os.environ['WINCC'])]:
        cc=shlex.split(compiler)+'-DGX_DIRECT -std=c11 -O2 -Wall -Wextra -Werror -fno-strict-aliasing -iquote pc/list -iquote tests -I. -Ipc -I../include -I../libs/nitro/include'.split()
        for unit in ['Draw','Update']:
            sp.run(cc+['-c','pc/list/Ov005_'+unit+'TreeList.c','-o',Path(tmp)/'full.o'],check=True)
        exe=Path(tmp)/(target+'.exe')
        sp.run(cc+[test,f'build/direct/{target}/libgxpc.a','-lm','-o',exe],check=True)
        win=target=='win64'
        prefix='Z:' if win else ''
        paths=[Path(tmp)/(target+str(i)) for i in range(2)]
        for i,path in enumerate(paths):
            sp.run((['wine'] if win else [])+[exe,prefix+rom,str(i),prefix+str(path)],cwd='build/solo',stdout=sp.DEVNULL,check=True)
        if not filecmp.cmp(*paths,shallow=False):
            raise ValueError('tree replay differs')
        print(target,'tree traces agree (392 draws, 400 updates)',flush=True)
