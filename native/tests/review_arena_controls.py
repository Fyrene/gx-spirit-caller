"""Refuse cursor escapes, different strides and DS pointer fields."""
from pathlib import Path
from review_arena import aliases, rewrite, slot_address
refs=aliases()
assert refs['data_ov002_022cf1a2']==0x36
assert refs['data_ov002_022cf1a4']==0x38
assert refs['data_ov002_022d0e6c']+0xb2==0x1db2
n=0
for suffix in ('DeFusion','MaskOfDispel','ShadowOfEyes'):
    path='Ov002_FitsSlot'+suffix+'.c'
    source=Path('../src/overlay002',path).read_text()
    native=Path('pc/fits',path).read_text()
    body=source[source.index('{',source.index('int Ov002_FitsSlot')):]
    assert slot_address(body,source,native)[1]=='slot-byte-cursor'
    for bad in (body.replace('0x868','0x864'),body.replace('20;','16;'),
                body+'if (slot) return 1;',body.replace('slot += col','slot += 1')):
        assert slot_address(bad,source,native)==(bad,'original')
        n+=1
for expr in ('D016C->f_d10','D016C->f_d91','data_ov002_022d0f2c + 1'):
    text='{return '+expr+';}'
    assert rewrite(text,'#include "ov002_core.h"',refs,'')==(text,'original')
    n+=1
print(n,'arena rejection checks OK')
