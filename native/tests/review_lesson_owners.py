"""Compare complete scene entry and exit functions, outside the build."""
from pathlib import Path
import sys
import struct
sys.path.insert(0,str(Path(__file__).resolve().parents[1]))
from overlay_data import overlay

def body(unit,name,native=False):
    base='pc/academy/lessons' if native else '../src/overlay010'
    text=Path(base,'ov010_'+unit+'.c').read_text()
    start=text.index('int Ov010_'+name+'(')
    return text[start:text.index('\n}',start)+2]

def check(unit,name,edits):
    s=body(unit,name)
    for old,new,count in edits:
        assert s.count(old)==count,(name,old,s.count(old))
        s=s.replace(old,new)
    assert s==body(unit,name,True),name

def owners():
    for method in ('ClearButton','ClearScrollBar'):
        source=Path('../src/overlay010/Ov010_'+method+'.c').read_text()
        assert source.replace('ov010_', 'ov015_').replace('Ov010_', 'Ov015_')==Path(
            '../src/overlay015/Ov015_'+method+'.c').read_text()
    assert '    CardData_SetWork(work);' in Path('pc/card_work.c').read_text()
    check('scene','StartScene',[
        ('    NNS_FndInitAllocatorForExpHeap(&gOv010_Allocator, data_02104f1c.heap, 4);\n','',1),
        ('    NNS_G2dInitAnimCtrl(&gOv010_AnimationControl);\n','',1),
        ('    Ov010_InitSpriteProxies();\n','',1),
        ('CardData_SetWork(gOv010_Scene.gameText)','pc_bind_card_tables(&gOv010_Scene.gameText)',1),
        ('CardData_Load(gOv010_Scene.gameText[0])','CardData_Load(gSave.language)',1),
        ('gameText[0]','gameText.language',1)])
    check('scene','FinishScene',[('    Memory_FreeGroups();',
        '    SpriteList_Free(ENGINE_MAIN);\n    SpriteList_Free(ENGINE_SUB);\n    Memory_FreeGroups();',1)])
    for key in ('Tutorial','Puzzles'):
        local=key.lower()
        owner='gOv010_'+key
        check(local,'Finish'+key,[
            (f'Ov010_FreeSpriteBanks(&{owner}.animationFile, &{owner}.cellFile,\n        &{owner}.animationBank, &{owner}.cellBank);',
             f'SpriteSet_Free({local}->animationBank, {local}->sequences, {local}->loaded);',1)])
        edits=[('Ov010_ClearButton','Ov015_ClearButton',2 if key=='Tutorial' else 1),
               ('Ov010_ClearScrollBar','Ov015_ClearScrollBar',1),
               ('gOv010_ScrollBar','gOv015_ScrollBar',1 if key=='Tutorial' else 2),
               ('Strlen(GameText_Get(', '(int)strlen(GameText_Get(',1 if key=='Tutorial' else 2)]
        if key=='Tutorial':
            edits+=[('data_020c3f54','"/DataRoom/tutotree.bin"',1),
                    ('(TextPlace *)(tutorial->names + tutorial->nameOffsets[i])',
                     'tutorial->names + tutorial->nameOffsets[i]',1)]
        else:
            edits+=[('data_020c3f4c.path','"/DataRoom/puzzletree.bin"',1),
                    ('CardData_SetWork(gOv010_Puzzles.gameText)','pc_bind_card_tables(&gOv010_Puzzles.gameText)',1),
                    ('gameText[0]','gameText.language',1),
                    ('int i, count, name, puzzle, id;', 'int i, name, puzzle, id;',1),
                    ('            count = 0;              /* the row of the puzzle, but nothing uses it */\n','',1),
                    ('count += Ov010_CountShownPuzzles','Ov010_CountShownPuzzles',2)]
        check(local,'Init'+key,edits)
    print('6 complete lesson entry and exit bodies matched')

if __name__=='__main__':
    owners()
    rom=Path(sys.argv[1]).read_bytes()
    for module,addr in [(10,0x21b8a60),(15,0x21b5ba0)]:
        base,data=overlay(rom,module)
        names=[data[a-base:data.index(0,a-base)] for a in struct.unpack_from('<4I',data,addr-base)]
        assert names==[b'/DataRoom/parts.LZ'+ext for ext in (b'ncgr',b'nclr',b'nanr',b'ncer')]
