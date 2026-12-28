"""Replay EUR and PC title phases in independent processes. No backup I/O."""
from pathlib import Path
import filecmp, os, shlex, subprocess as sp, sys, tempfile
rom=str(Path(sys.argv[1]).resolve())
template=Path(__file__).with_suffix('.inc').read_text()
src=Path('../src/overlay018/ov018_title.c').read_text()
def function(name):
    start=src.index('int Ov018_'+name+'Title(void) {')
    return src[start:src.index('\n}',start)+2].replace('int Ov018_'+name+'Title(', 'int eur_'+name+'(')

init=function('Init').replace('NNS_FndInitAllocatorForExpHeap(&gOv018_Allocator, data_02104f1c.heap, 4)',
                              'scene_init_allocator(&gOv018_Allocator, PC_SCENE_HEAP, 4)')
init=init.replace('gOv018_Title.unusedControl','unused').replace('CardData_SetWork(gOv018_Title.gameText)','pc_bind_card_tables(&gOv018_Title.gameText)')
init=init.replace('gameText[0]','gameText.language')
finish=function('Finish').replace('Ov018_FreeSpriteBanks(&gOv018_Title.animationFile, &gOv018_Title.cellFile)','Ov018_FreeSpriteBanks(&gOv018_Title)')
run=function('Run').replace('int n, map, text;', 'int n; uintptr_t map, text;')
run=run.replace('n = (int)G2_GetBG0CharPtr();','uintptr_t ptr = (uintptr_t)G2_GetBG0CharPtr();')
run=run.replace('(void *)n, 0x8000','(void *)ptr, 0x8000').replace('(char *)n + TILE_SIZE','(char *)ptr + TILE_SIZE')
run=run.replace('map = (int)G2','map = (uintptr_t)G2').replace('text = (int)GameText','text = (uintptr_t)GameText')
run=run.replace('Ov018_FreeSpriteBanks(&title->animationFile, &title->cellFile)','Ov018_FreeSpriteBanks(title)')
for kind in ['WHIRL','MENU']:
    run=run.replace('Ov018_LoadSpriteBanks(SPRITES_'+kind+', &title->animationFile, &title->cellFile,\n                &title->animationBank, &title->cellBank);',
                    'Ov018_LoadSpriteBanks(title, SPRITES_'+kind+');')
a=run.index('NNS_G2dInitCellAnimation(&title->whirl')
b=run.index('title->phaseDone = 1;',a)
run=run[:a]+'CHECK(title->sprites[0]->control.speed==ONE_FRAME);\n            CellAnimation_SetActive(title->sprites[0],1);\n            '+run[b:]
run=run.replace('NNS_G2dGetCellDataByIdx(title->cellBank, (u16)i)','raw_cell(title,(u16)i)')
template=template.replace('/* EUR */','\n'.join([init,run,finish]))
with tempfile.TemporaryDirectory() as tmp:
    test=Path(tmp)/'cycle.c'
    test.write_text(template)
    for target,compiler in [('host','cc'),('win64',os.environ['WINCC'])]:
        cc=shlex.split(compiler)+'-DGX_DIRECT -std=c11 -O2 -Wall -Wextra -Werror -fno-strict-aliasing -iquote ../include -I. -Ipc -I../include -I../libs/nitro/include'.split()
        sp.run(cc+['-c','pc/title/ov018_title.c','-o',Path(tmp)/'full.o'],check=True)
        exe=Path(tmp)/(target+'.exe')
        sp.run(cc+[test,f'build/direct/{target}/libgxpc.a','-lm','-o',exe],check=True)
        win=target=='win64'
        prefix='Z:' if win else ''
        paths=[Path(tmp)/(target+str(i)) for i in range(2)]
        for i,path in enumerate(paths):
            sp.run((['wine'] if win else [])+[exe,prefix+rom,str(i),prefix+str(path)],cwd='build/solo',check=True)
        if not filecmp.cmp(*paths,shallow=False):
            raise ValueError('title replay differs')
        print(target,'title traces agree',flush=True)
