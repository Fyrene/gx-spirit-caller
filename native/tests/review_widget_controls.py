from review_shared_ui import normalized, rewrite, pairs, sprite

deps=pairs()
assert deps['Ov015_UpdateButton']=={'Ov015_AddButtonSprite'}
assert deps['Ov015_AddButtonSprite']=={'Ov015_IsButtonDown'}
assert deps['Ov015_SetScrollRange']=={'Ov015_GetScrollValue','Ov015_SetScrollValue','Ov015_SetScrollPage'}
assert normalized('Ov010_Test(b, 1)')!=normalized('Ov015_Test(b, 0)')
assert normalized('Ov010_Test(b, 1)')!=normalized('Ov015_Other(b, 1)')
assert normalized('gOv010_ScrollBar')!=normalized('gOv015_ScrollBar')
for text in ['{x->Ov010_UpdateButton(b,m,s);}','{return &Ov010_UpdateButton;}',
             '{return Ov010_Something(b,m,s);}','{return gOv010_ScrollBar;}']:
    assert rewrite(text,{'Ov015_UpdateButton'})==(text,'original')
text='NNS_G2dMakeCellToOams(*out, (u16)*room, bar->cells[cell], 0, position, 0, 0)'
assert sprite(text)[1]=='nonaffine-cell'
for before,after in [('0, position','matrix, position'),('position','other'),
                     ('[cell]','[cell+1]'),('*room','room'),('0, 0)','0, 1)')]:
    modified=text.replace(before,after)
    assert sprite(modified)==(modified,'original')
print('UI dependencies and 12 negative checks OK')
