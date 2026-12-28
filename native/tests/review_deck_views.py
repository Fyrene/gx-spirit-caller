"""Offline overlay 6 contracts for solo list pages and filter columns."""
from hashlib import sha256
from pathlib import Path

EUR = {
    'Ov006_DrawPopupSections': 'a7828ed6b9b72424177a166c6bd63000290e115b5a235e530bf5f25ddcb96c52',
    'Ov006_UpdatePopupItems': '5cd703177e6d7602289aec81b3c91600f12e5570da24387cfa8ab39cb1c5ec8b',
    'Ov006_IndexSections': '70119be37badc6808dd6d1317b8ee78cd6168c369e4dcbcc16cb23f09bb0cb12',
    'Ov006_InitListPage': 'ce92172ee387fe2fe70b481daecb31732e7028f3b877970333d99e47d931e253',
    'Ov006_FinishListPage': '4c94cd2575354c54150a1561bbc717dc4f1b0c4366bc8d09a0eb32d19e4d0889',
    'Ov006_PassesFilters': '0a5adccce35893970a86d53047c3f85ef4e2a1eb840dccd9e747c14057bb4dab',
    'Ov006_FilterList': '2338e698dfeeb86cce3a2bfc6c660b509fe37c7e6644059ac887b2b5aeda943b',
    'Ov006_CountSameCards': '49dd13d38b5a3f4fa27f535df5ed2ce9593cf1d92ff2c39c6b2229a876d9d74e',
}

def verify_aliases():
    root=Path('../config/eur/arm9')
    main=(root/'symbols.txt').read_text().splitlines()
    ov=(root/'overlays/ov006/symbols.txt').read_text().splitlines()
    for name,address in [('gSave',0x02104f4c),('data_02104f54',0x02104f54)]:
        assert f'{name} kind:bss addr:0x{address:08x}' in main
    assert 'gOv006_Filters kind:bss addr:0x0224f400' in ov
    for col in range(1,7):
        a=0x0224f400+2*col
        assert f'data_ov006_{a:08x} kind:bss addr:0x{a:08x}' in ov
    for base in ('../include','pc/deck'):
        text=(Path(base)/'game/ov006_scene.h').read_text()
        assert text.count('Ov006_InitListPage(&gOv006_ListPage, mode, timed)')==1

FLAGS=('data_02104f54','pc_list_picture_flags()',1)
COLUMNS=('FRAME','LEVEL','ATTRIBUTE','TYPE','ICON','GENRE')
BOUNDS=('    }\n    count = store->counts[list];',
        '    default: return 0;\n    }\n    count = store->counts[list];',1)
RULES={
    'Ov006_DrawPopupSections':(('Popup *',),[('int section;', 'int section = -1;',1)]),
    'Ov006_UpdatePopupItems':(('Popup *',),[('int item;', 'int item = 0;',1)]),
    'Ov006_IndexSections':(('CardStore *','int'),[
        ('KindCounts *kinds;', 'u16 *kinds;',1),
        ('SectionStarts *starts;', 'short *sections, *copySections;',1),
        ('    }\n\n    kinds =', '    default: return 0;\n    }\n\n    kinds =',1),
        ('(KindCounts *)((char *)store + list * sizeof(store->kindCounts[0]))',
         'store->kindCounts[list]',1),
        ('starts = (SectionStarts *)((char *)store + list * sizeof(store->sections[0]));',
         'sections = store->sections[list]; copySections = store->copySections[list];',1),
        ('kinds->counts[','kinds[',3),
        ('starts->sections[','sections[',1),
        ('starts->copySections[','copySections[',1),
        ('*SECTION_START(starts, section)','sections[section]',2),
        ('*COPY_SECTION_START(starts, section)','copySections[section]',1)]),
    'Ov006_InitListPage':(('ListPage *','int','int'),[
        FLAGS,('Fill32(0, &gOv006_ListPage, sizeof(ListPage));','Fill32(0, page, sizeof(*page));',1)]),
    'Ov006_FinishListPage':(('ListPage *',),[FLAGS]),
    'Ov006_PassesFilters':(('int','int'),[
        (f'data_ov006_{0x0224f400+2*i:08x}[list][0]',f'gOv006_Filters[list][FILTER_{field}]',count)
        for i,(field,count) in enumerate(zip(COLUMNS,(2,1,1,1,2,1)),1)]),
    'Ov006_FilterList':(('CardStore *','int'),[BOUNDS]),
    'Ov006_CountSameCards':(('CardStore *','int','int','int *'),[BOUNDS]),
}

def candidate(name,body,params,legacy):
    if name not in EUR or sha256(legacy.encode()).hexdigest()!=EUR[name]:
        return body,'original'
    verify_aliases()
    types,edits=RULES[name]
    if params is None or tuple(t for t,_ in params)!=types or any(
            body.count(old)!=count for old,_,count in edits):
        return body,'original'
    for old,new,_ in edits:
        body=body.replace(old,new)
    return body,'deck-view-'+name[6:]

if __name__=='__main__':
    assert RULES.keys()==EUR.keys()
    for name,(types,edits) in RULES.items():
        src=Path('../src/overlay006',name+'.c').read_text()
        params=[(t,'x') for t in types]
        body=' '.join(old for old,_,count in edits for _ in range(count))
        assert candidate(name,body,params,src)[1].startswith('deck-view-')
        for bad in (body[1:],body+body):
            assert candidate(name,bad,params,src)[1]=='original'
        assert candidate(name,body,params[:-1],src)[1]=='original'
        assert candidate(name,body,params,src+'!')[1]=='original'
    print('8 deck contracts, 32 negative controls')
