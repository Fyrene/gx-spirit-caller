"""Offline scene presentation views. Whole-source pins for EUR only."""
from hashlib import sha256
from pathlib import Path

QUIZ='9f9148593c24722c029377f3d4d2dd93a713c69656997e8f14b04936a61c02bc'
EUR={
    **{'Ov020_Draw'+n:QUIZ for n in ('Answer','Question','Title','ResultNumber')},
    'Ov021_DrawScripts':'79147338568c1be2c3779c89dac76119d4d2dfcc5c92f017fc5d7b6b036fb532',
    'Ov009_DrawKeypad':'9108dd7e90acf527d082e68ac38ee268a23d6e874f6b1c7e9871000b5c4b49e2',
    'Ov009_DrawDisplay':'f7d3651150b3b62b256e540eab79f3d53ba6390b1815ce61db744e674958c74f',
    'Ov009_RunPassword':'9ebd62fd82ae471e5eb584118915ea07c19f7f4a3b9efc2b83504b7258248719',
    'Ov009_CheckPassword':'1280cc070b89ce60062e28ed3126bad0ef6c38db527072155eca9b69db426387',
    'Ov009_IsCardAvailable':'b49e2dced4f89a312040f65b06849a93419450bcee982edd3d2adbdd55ea87cd',
    'Ov008_UpdatePackShop':'7e05f307b4e08a580f7f79eed90c30f2f0d1ae23d5d9bd88d6c4f2acc9493136',
}

def aliases():
    root=Path('../config/eur/arm9')
    symbols=(root/'symbols.txt').read_text().splitlines()
    for delta in (0,0xa00,0x1000):
        addr=0x02104f4c+delta
        name=f'data_{addr:08x}' if delta else 'gSave'
        assert f'{name} kind:bss addr:0x{addr:08x}' in symbols
    ov=(root/'overlays/ov009/symbols.txt').read_text().splitlines()
    for name,address in [('CursorTiles',0x021ad82c),('CursorColours',0x021ad84c),
                         ('Buttons',0x021ada18),('MoneyIcon',0x021ada18+16*12),
                         ('MoneyBox',0x021ada18+17*12)]:
        assert f'gOv009_{name} kind:data(any) addr:0x{address:08x}' in ov

LINE=('gTextState.unk20_23 = 0;', 'gTextState.flags &= ~TEXT_ONE_LINE;',1)
RULES={
    'Ov020_DrawAnswer':(('int','int','int'),[LINE]),
    'Ov020_DrawQuestion':(('int',),[LINE,*[
        (f'gTextState.unk24_8 = {v};\n    gTextState.unk24_12 = {v};',
         f'gTextState.marginRight = gTextState.marginBottom = {v};',1) for v in (0,1)]]),
    'Ov020_DrawTitle':((),[LINE,
        ('sprintf(title, GameText_Get(TEXT_QUESTION_NUMBER), q->round);',
         'if (snprintf(title, sizeof title, GameText_Get(TEXT_QUESTION_NUMBER), q->round) >= (int)sizeof title) abort();',1),
        ('STD_CopyString(title, GameText_Get(TEXT_RESULT));',
         'if (snprintf(title, sizeof title, "%s", GameText_Get(TEXT_RESULT)) >= (int)sizeof title) abort();',1)]),
    'Ov020_DrawResultNumber':(('int',),[
        ('NNS_G2dInitImageProxy(gOv020_ImageProxy);','',1),
        ('NNS_G2dInitImagePaletteProxy(gOv020_PaletteProxy);','',1),
        ('sprintf(text, gOv020_ResultNumberFormat, round + 1);',
         'if (snprintf(text, sizeof text, gOv020_ResultNumberFormat, round + 1) >= (int)sizeof text) abort();',1)]),
    'Ov021_DrawScripts':((),[
        ('REG_SWAP_BUFFERS = (gDepthBufferW << 1) | gManualSort;',
         'G3_SwapBuffers(gManualSort, gDepthBufferW);',1)]),
    'Ov009_CheckPassword':(('Keypad *',),[
        ('data_0210594c[0x70]','gSave.spiritStates[12].level',1)]),
    'Ov009_IsCardAvailable':(('Keypad *','int'),[
        ('int number = Card_GetPack(card);','(void)keypad; int number = Card_GetPack(card);',1),
        ('return ((1 << (number - 1)) & *(int *)(data_02105f4c + 0x864)) != 0;',
         'return number > 0 && ((1u << (number - 1)) & (u32)gSave.unk1864) != 0;',1)]),
    'Ov009_DrawKeypad':(('Keypad *',),[
        ('CursorColours colours = gOv009_CursorColours;','',1),
        ('colours.colours','gOv009_CursorColours',1),('u16 *picture;','',1),
        ('picture = (u16 *)&gOv009_Money','button = &gOv009_Money',2),
        *[(f'picture[{n}]','button->'+key,2)
          for n,key in [(0,'x'),(1,'y'),(4,'priority'),(5,'list')]]]),
    'Ov009_DrawDisplay':(('Display *',),[
        ('CursorTiles cursor = gOv009_CursorTiles;','',1),
        ('cursor.tiles[','gOv009_CursorTiles[',1)]),
    'Ov009_RunPassword':((),[
        ('REG_SWAP_BUFFERS = (gDepthBufferW << 1) | gManualSort;',
         'G3_SwapBuffers(gManualSort, gDepthBufferW);',1)]),
    'Ov008_UpdatePackShop':((),[('REG_SWAP_BUFFERS = 1;','G3_SwapBuffers(1, 0);',1)]),
}

def candidate(name,body,params,legacy):
    if name not in EUR or sha256(legacy.encode()).hexdigest()!=EUR[name]:
        return body,'original'
    aliases()
    types,edits=RULES[name]
    if params is None or tuple(t for t,_ in params)!=types or any(
            body.count(old)!=count for old,_,count in edits):
        return body,'original'
    for old,new,_ in edits:
        body=body.replace(old,new)
    return body,'counter-view-'+name[6:]

if __name__=='__main__':
    assert RULES.keys()==EUR.keys()
    for name,(types,edits) in RULES.items():
        src=Path('../src/overlay'+name[2:5],'ov020_quiz.c' if name.startswith('Ov020_') else name+'.c').read_text()
        params=[(t,'x') for t in types]
        body=' '.join(old for old,_,count in edits for _ in range(count))
        assert candidate(name,body,params,src)[1].startswith('counter-view-')
        for bad in (body[1:],body+body):
            assert candidate(name,bad,params,src)[1]=='original'
        assert candidate(name,body,params+[('int','y')],src)[1]=='original'
        assert candidate(name,body,params,src+'!')[1]=='original'
    print('11 scene contracts, 44 negative controls')
