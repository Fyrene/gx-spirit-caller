"""Restrict UI sharing to checked EUR call targets and ordered ROM tables."""
import csv
from pathlib import Path
import re
import struct
import sys
import review_shared_ui as ui
from review_inventory import exports

LIST={'GetScrollValue','SetCursorRange','SetCursorRow','SetScrollValue','UpdateCursor','UpdateScrollBar'}
NAMES={'Ov010_UpdatePuzzleList','Ov010_UpdateTutorialList','Ov010_LoadGraphics','Ov010_FadeOut'}

def backgrounds(rom):
    sys.path.insert(0,str(Path(__file__).resolve().parents[1]))
    from overlay_data import overlay
    tables=[]
    for i,addr in [(10,0x21b8a70),(15,0x21b5bb0)]:
        base,data=overlay(rom,i)
        offsets=struct.unpack_from('<6I',data,addr-base)
        tables.append([data[p-base:data.index(0,p-base)].decode() for p in offsets])
    source=Path('pc/list/scene.c').read_text()
    order=re.findall(r'^    (gOv015_Path\w+),',Path('../src/overlay015/gOv015_BackgroundFiles.c').read_text(),re.M)
    paths=dict(re.findall(r'char (gOv015_Path\w+)\[\] = "([^"]+)";',source))
    assert len(order)==6 and [paths[k] for k in order]==tables[0]==tables[1]
    for stem in ('LoadBackground','BackgroundFiles'):
        prefix='gOv' if stem=='BackgroundFiles' else 'Ov'
        bodies=[]
        for i in ('010','015'):
            text=Path('../src/overlay'+i,prefix+i+'_'+stem+'.c').read_text()
            bodies.append(ui.normalized(text.replace('ov010_core','ov015_core').replace('gOv010_', 'gOv015_')))
        assert bodies[0]==bodies[1]
    for h in ('../include/game/ov010_core.h','../include/game/ov015_core.h','pc/list/game/ov015_core.h'):
        t=Path(h).read_text()
        assert 'enum { MAIN_BG0, MAIN_BG1, MAIN_BG2, MAIN_BG3, SUB_BG0, SUB_BG1, SUB_BG2, SUB_BG3 };' in t
        assert 'BG_FILE_ACADEMY, BG_FILE_TUTORIAL, BG_FILE_PUZZLE, BG_FILE_NORMAL, BG_FILE_MAIL, BG_FILE_DETAIL_BAR, BG_FILES' in ' '.join(t.split())

def approved(flags,targets,rom):
    backgrounds(rom.read_bytes())
    allowed=ui.approved(flags,targets)
    cursor='Ov015_UpdateCursor'
    assert ui.pairs()[cursor]<=allowed
    with open('../docs/batches/eur-review.tsv') as stream:
        row,=[r for r in csv.DictReader(stream,delimiter='\t') if r['name']==cursor]
    assert row['evidence']=='list-cells' and row['status']=='justified'
    for k,path in [(cursor,'pc/list/'+cursor+'.c'),('Ov015_LoadBackground','../src/overlay015/Ov015_LoadBackground.c')]:
        for target in targets:
            assert exports(Path('build/direct',target,'libgxpc.a'))[k]==1 and (target,path) in flags
        allowed.add(k)
    reg=Path('pc/display_regs.h').read_text()
    assert '#define REG_DISPCNT (*(volatile u32 *)(host_io+0))' in reg
    assert '#define REG_MASTER_BRIGHT ((u16 *)(host_io+108))' in reg
    for name in sorted(NAMES):
        unit='scene' if name in ('Ov010_LoadGraphics','Ov010_FadeOut') else (
            'puzzles' if name=='Ov010_UpdatePuzzleList' else 'tutorial')
        src=Path('../src/overlay010','ov010_'+unit+'.c').read_text()
        start=src.index('int '+name+'(')
        body=src[start:src.index('\n}',start)+2]
        assert rewrite(name,body,allowed)[1]!='original'
        assert rewrite(name+'Other',body,allowed)[1]=='original'
        if name=='Ov010_FadeOut':
            for reg in ('0x04000000','0x6c','PLANES_MASK'):
                assert rewrite(name,body.replace(reg,'unknown'),allowed)[1]=='original'
        else:
            for k in (['LoadBackground'] if name=='Ov010_LoadGraphics' else LIST):
                assert rewrite(name,body,allowed-{'Ov015_'+k})[1]=='original'
    return allowed

def rewrite(name,body,allowed):
    if name not in NAMES:
        return body,'original'
    if name=='Ov010_FadeOut':
        edits=[('    u32 registers = 0x04000000;     /* those of the main engine; the macros do not match here */\n',''),
               ('''        value = *(u32 *)registers;
        value &= ~PLANES_MASK;
        *(u32 *)registers = value;
        GXx_SetMasterBrightness_((u16 *)(registers + 0x6c), -16);''',
                '''        REG_DISPCNT &= ~PLANES_MASK;
        GXx_SetMasterBrightness_(REG_MASTER_BRIGHT, -16);''')]
        if any(body.count(old)!=1 for old,_ in edits) or 'value' in body.split(edits[1][0])[1]:
            return body,'original'
        for old,new in edits:
            body=body.replace(old,new)
        return body,'lesson-registers'
    keys={'LoadBackground'} if name=='Ov010_LoadGraphics' else LIST
    calls=set(re.findall(r'\bOv010_(\w+)\(',body))
    providers={'Ov015_'+k for k in keys}
    if not keys<=calls or not providers<=allowed:
        return body,'original'
    return ui.rewrite(body,providers)
