"""Run from native with the EUR image argument and WINCC."""
from pathlib import Path
import os, shlex, subprocess as sp, sys, tempfile

rom = str(Path(sys.argv[1]).resolve())
template = Path(__file__).with_suffix('.inc').read_text()
def function(path, signature):
    s=Path(path).read_text()
    start=s.index(signature)
    return s[start:s.index('\n}',start)+2]

start=function('../src/main/Script_Start.c','int Script_Start(')
start=start.replace('int Script_Start(', 'static int eur_start(').replace('(int *)data_02194340','&data_02194340.state')
opening=function('../src/overlay008/Ov008_StartOpeningScript.c','void Ov008_StartOpeningScript(')
opening=opening.replace('Ov008_StartOpeningScript','eur_open').replace('int path;', 'char *path;')
opening=opening.replace('Script_Open(data_020f87d8)', 'Script_Open(duel_script_header(PC_SHOP_OPENING))')
opening=opening.replace('Script_Start((Script *)data_020f87d8)', 'eur_start(header)').replace('(int)gOv008_PathNoCard','gOv008_PathNoCard')
draw=function('../src/overlay008/Ov008_DrawFrame.c','void Ov008_DrawFrame(')
draw=draw.replace('Ov008_DrawFrame','eur_draw').replace('cart->control.active = 1;', 'CellAnimation_SetActive(cart,1);')
template=template.replace('/* EUR */',start+'\n'+opening+'\n'+draw)
with tempfile.TemporaryDirectory() as tmp:
    test = Path(tmp)/'pack.c'
    test.write_text(template)
    for target, compiler in [('host','cc'),('win64',os.environ['WINCC'])]:
        cc = shlex.split(compiler) + '-DGX_DIRECT -std=c11 -O2 -Wall -Wextra -Werror -fno-strict-aliasing -iquote pc/shop -I. -Ipc -I../include -I../libs/nitro/include'.split()
        for unit in ['StartOpeningScript','DrawFrame']:
            sp.run(cc+['-c','pc/shop/Ov008_'+unit+'.c','-o',Path(tmp)/'unit.o'],check=True)
        exe=Path(tmp)/(target+'.exe')
        sp.run(cc+[test,f'build/direct/{target}/libgxpc.a','-lm','-o',exe],check=True)
        win=target=='win64'
        sp.run((['wine'] if win else [])+[exe,('Z:' if win else '')+rom],cwd='build/solo',check=True)
