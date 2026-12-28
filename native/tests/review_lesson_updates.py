"""Audit tutorial and puzzle frame dispatch against the two EUR sources."""
from pathlib import Path
import re
import sys
import review_shared_ui as ui
from review_lesson_owners import body
from review_objects import production_flags, TARGETS

def update(key, allowed):
    owner=key.lower()
    name='Update'+key
    src=body(owner,name)
    actual=body(owner,name,True)
    providers={'ClearMap','ClearTiles','UpdateButton'}
    if key=='Tutorial':
        providers.update(('GetScrollValue','SetScrollRange','SetScrollValue','UpdateScrollBar'))
    else:
        providers.add('WriteMap')
    expected={'Ov015_'+p for p in providers}
    assert expected<=allowed,expected-allowed
    assert set(re.findall(r'Ov015_\w+',actual))==expected
    candidate,rule=ui.rewrite(src,expected)
    assert rule=='shared-ui'
    edits=[('NNS_G2dTickCellAnimation(&'+owner+'->newIcon, ONE_FRAME);',
            'NNS_G2dTickCellAnimation('+owner+'->newIcon, ONE_FRAME);'),
           (f'{owner}->iconCells[ICON_NEW] = {owner}->newIcon.cell;',
            f'if (!pc_bank_cell({owner}->animationBank, {owner}->newIcon->cell, &{owner}->iconCells[ICON_NEW])) abort();')]
    if key=='Puzzles':
        edits.extend([('CardData_SetWork(puzzles->gameText);','pc_bind_card_tables(&puzzles->gameText);'),
                      ('puzzles->gameText[0] = gSave.language;', 'puzzles->gameText.language = gSave.language;')])
    for old,new in edits:
        assert candidate.count(old)==1
        candidate=candidate.replace(old,new)
    assert candidate==actual
    # Match the raw sequence selectors to the bank verified by review-mail-scene.
    selectors=[]
    for base in ('../src/overlay010','pc/academy/lessons'):
        text=Path(base,'ov010_'+owner+'.c').read_text()
        start=text.index('static const u16 listIcons[')
        table=text[start:text.index('\n};',start)]
        selectors.append(table)
        assert re.findall(r'ANIMATION_NEW\w*',table)==['ANIMATION_NEW']*2+[
            'ANIMATION_NEW_'+s for s in ('GERMAN','FRENCH','ITALIAN','SPANISH')]
        if key=='Puzzles':
            assert '{ CELL_BRANCH_OPEN, CELL_BRANCH_CLOSED, CELL_SOLVED, CELL_UNSOLVED, new }' in text
    assert selectors[0]==selectors[1]
    loader=body(owner,'Load'+key.rstrip('s')+'Graphics',True)
    for statement in ('pc_load_list_parts(&X->animationBank, &X->cellBank, X->sequences, X->loaded);',
                      'unsigned index = listIcons[gSave.language][i];',
                      'X->newIcon = X->sequences[index];','CellAnimation_SetActive(X->newIcon, 1);'):
        assert loader.count(statement.replace('X->',owner+'->'))==1
    return expected

def loader(key, allowed):
    owner=key.lower()
    name='Load'+key.rstrip('s')+'Graphics'
    expected={'Ov015_'+word for word in (
        'DrawTitle InitCursor LoadBackground PlaceScrollBarPart SetButtonArea SetButtonCallback '
        'SetButtonCells SetButtonKind SetCursorArea SetScrollBarCells SetScrollPage SetScrollRange').split()}
    assert expected<=allowed,expected-allowed
    candidate,rule=ui.rewrite(body(owner,name),expected)
    assert rule=='shared-ui' and set(re.findall(r'Ov015_\w+',candidate))==expected
    old="""    Ov010_LoadSpriteGraphics(VRAM_2D_SUB, 0, 0);
    Ov010_LoadSpriteBanks(&gOv010_KEY.animationFile, &gOv010_KEY.cellFile,
        &gOv010_KEY.animationBank, &gOv010_KEY.cellBank);
    for (i = 0; i < ICONS; i++) {
        switch (i) {
        case ICON_NEW:
            NNS_G2dInitCellAnimation(&X->newIcon,
                NNS_G2dGetAnimSequenceByIdx(X->animationBank,
                    listIcons[gSave.language][i]),
                X->cellBank);
            NNS_G2dSetCellAnimationSpeed(&X->newIcon, FX(1));
            X->newIcon.control.active = 1;
            X->iconCells[i] = X->newIcon.cell;
            break;
        default:
            X->iconCells[i] = NNS_G2dGetCellDataByIdx(X->cellBank,
                listIcons[gSave.language][i]);
            break;
        }
    }""".replace('_KEY.', '_'+key+'.').replace('X->',owner+'->')
    new="""    pc_load_list_parts(&X->animationBank, &X->cellBank, X->sequences, X->loaded);
    for (int i = 0; i < ICONS; ++i) {
        unsigned index = listIcons[gSave.language][i];
        if (i == ICON_NEW) {
            if (index >= 6 || !X->sequences[index]) abort();
            X->newIcon = X->sequences[index];
            CellAnimation_SetActive(X->newIcon, 1);
            index = X->newIcon->cell;
        }
        if (!pc_bank_cell(X->animationBank, index, &X->iconCells[i])) abort();
    }""".replace('X->',owner+'->')
    for a,b,n in [('    int i;\n','',1),(old,new,1),
                  (owner+'->cellBank, cells.cells',owner+'->animationBank, cells.cells',3),
                  (owner+'->animationBank, '+owner+'->cellBank);',
                   owner+'->animationBank, '+owner+'->sequences[0]);',1)]:
        if n==1 and 'sequences[0]' in b:
            prefix='Ov015_InitCursor(&'+owner+'->cursor, '
            a,b=prefix+a,prefix+b
        assert candidate.count(a)==n,(a,candidate.count(a))
        candidate=candidate.replace(a,b)
    assert candidate==body(owner,name,True)
    return expected

if __name__=='__main__':
    import csv
    from review_lesson_ui import backgrounds
    backgrounds(Path(sys.argv[1]).read_bytes())
    flags=production_flags()
    allowed=ui.approved(flags,TARGETS)
    pairs=ui.pairs()
    with open('../docs/batches/eur-review.tsv') as stream:
        entries={r['name']:r for r in csv.DictReader(stream,delimiter='\t')}
    for name in ('Ov015_SetButtonCells','Ov015_SetScrollBarCells','Ov015_InitCursor','Ov015_LoadBackground'):
        if name=='Ov015_LoadBackground':
            path='../src/overlay015/'+name+'.c'
        else:
            assert pairs[name]<=allowed
            row=entries[name]
            assert row['evidence']=='list-cells' and row['status']=='justified'
            path='pc/list/'+name+'.c'
        for target in TARGETS:
            assert (target,path) in flags and ui.exports(Path('build/direct',target,'libgxpc.a'))[name]==1
        allowed.add(name)
    enums=[]
    for path in ('../include/game/ov010_core.h','pc/academy/lessons/game/ov010_core.h'):
        text=Path(path).read_text()
        assert 'enum { ANIMATION_NEW = 1, ANIMATION_NEW_GERMAN, ANIMATION_NEW_FRENCH, ANIMATION_NEW_ITALIAN, ANIMATION_NEW_SPANISH };' in ' '.join(text.split())
        start=text.rindex('enum',0,text.index('CELL_RETURN,'))
        enums.append(ui.normalized(text[start:text.index('};',start)+2]))
    assert enums[0]==enums[1]
    for path in ('../include/game/ov010_core.h','../include/game/ov015_core.h','pc/list/game/ov015_core.h'):
        assert 'enum { TITLE_TUTORIAL = 1, TITLE_PUZZLE, TITLE_MAIL };' in Path(path).read_text()
    providers=set()
    for key in ('Tutorial','Puzzles'):
        providers.update(update(key,allowed))
        providers.update(loader(key,allowed))
    print('Four full lesson bodies matched with',len(providers),'shared EUR callees')
