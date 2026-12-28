"""Card work and deck stores. Proof domain is successful EUR initialization."""
from pathlib import Path

SCENES={
    'DeckEdit':('DeckEdit','Could not initialize deck storage'),
    'DeckTune':('DeckTune','Deck tuning requires both EUR decks'),
    'CardList':('Recipes','Cannot initialize card collection'),
    'RecipeView':('Recipes','Cannot initialize recipes'),
    'LimitList':('LimitList','Cannot initialize limit list'),
}


def check():
    header=Path('../include/game/ov006_scene.h').read_text()
    assert '#define TEXTS_WORDS 15\n' in header
    for scene in SCENES:
        assert 'gOv006_'+scene+'Texts[TEXTS_WORDS]' in header
    assert 'gOv006_CardListPackTexts[3]' in Path('../src/overlay006/ov006_card_list.c').read_text()
    symbols=Path('../config/eur/arm9/overlays/ov003/symbols.txt').read_text()
    assert 'gOv003_SceneState kind:bss addr:0x021cf6c0' in symbols
    assert 'gOv003_GameText kind:bss addr:0x021cf6c8' in symbols
    assert 'int gameText[15];' in Path('../include/game/ov003_core.h').read_text()


def rewrite(module,name,body,src):
    if module=='overlay003' and name=='Ov003_InitJanken':
        bind='CardData_SetWork(gOv003_GameText);'
        if body.count(bind)==1:
            return body.replace(bind,'pc_janken_card_work();'),'tables-static'
    if module=='main' and name.startswith('MonsterPicture_'):
        new=body
        if name=='MonsterPicture_SetWork':
            new=new.replace('*(void **)(gCardData + 8) = a0;', 'picture_slot = slot;')
            new=new.replace('Fill32(0, a0, 4);','*slot = NULL;')
        elif name=='MonsterPicture_LoadIndex':
            new=new.replace('int r;','void *r;')
            new=new.replace('*(*(int **)(gCardData + 8))','*picture_slot')
        elif name=='MonsterPicture_FreeIndex':
            new=new.replace('gCardData.slot','picture_slot')
        if new!=body:
            return new,'tables-images'
    if module!='overlay006':
        return body,'original'
    for scene,(store,diagnostic) in SCENES.items():
        if name!='Ov006_Init'+scene:
            continue
        bind='CardData_SetWork(gOv006_'+scene+'Texts);'
        call='Ov006_InitStoreFor'+store+'(&gOv006_CardStore)'
        if (body.count(bind)!=1 or body.count(call+';')!=1 or
                'static DuelCardTables texts;' not in src):
            break
        new=body.replace(bind,'pc_bind_card_tables(&texts);')
        if scene=='CardList':
            if 'static PcPackTables packs;' not in src:
                break
            new=new.replace('PackText_SetWork(gOv006_CardListPackTexts);','PackText_SetWork(&packs);')
        # All slots loaded successfully in review-store-owners. Preserve the
        # explicit native failure path outside that domain in both objects.
        guarded='if (!'+call+') { fputs("'+diagnostic+'\\n", stderr); abort(); }'
        return new.replace(call+';',guarded),'tables-store-'+store
    return body,'original'


if __name__=='__main__':
    check()
    for scene,(store,_) in SCENES.items():
        name='Ov006_Init'+scene
        bind='CardData_SetWork(gOv006_'+scene+'Texts);'
        call='Ov006_InitStoreFor'+store+'(&gOv006_CardStore);'
        src='static DuelCardTables texts; static PcPackTables packs;'
        for bad in (bind+call.replace('&gOv006_CardStore','store'),bind+bind+call,
                    bind+call+call,bind.replace('Texts','Other')+call):
            assert rewrite('overlay006',name,bad,src)[1]=='original'
    print('20 rejected store mismatches')
