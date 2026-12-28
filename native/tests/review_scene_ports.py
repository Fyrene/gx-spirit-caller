"""Audit only. Exact scene storage and register lvalues from the EUR headers."""
from pathlib import Path
import re

# Overlay owners are not interchangeable. Even identical addresses across
# two overlay lifetimes do not grant permission to substitute a name.
CARDS = {8:'gOv008_Shop.gameText',12:'gOv012_GameText',13:'gOv013_Scene.gameText',
         14:'gOv014_GameText',21:'gOv021_GameText'}
ALLOCATORS = {12:'gOv012_Room.allocator',13:'gOv013_Allocator'}
REG = {'*(u32 *)0x04000000':'REG_DISPCNT', '*(u32 *)0x04001000':'REG_DB_DISPCNT',
       '*(u16 *)0x04000304':'REG_POWCNT1',
       '*(volatile unsigned int *)0x040004ac':'*(volatile u32 *)(host_io + 0x4ac)'}

def check():
    for ov,owner in CARDS.items():
        header=Path(f'../include/game/ov{ov:03}_core.h').read_text()
        field='gameText' if ov==14 else owner.split('.')[-1]
        assert f'int {field}[15];' in header
        if ov==8:
            assert 'int packText[3];' in header
    symbols=Path('../config/eur/arm9/overlays/ov014/symbols.txt').read_text()
    assert 'gOv014_Scene kind:bss addr:0x021b5040' in symbols
    assert 'gOv014_GameText kind:bss addr:0x021b5048' in symbols
    header=Path('pc/display_regs.h').read_text()
    for name,bits,offset in [('REG_DISPCNT',32,0),('REG_DB_DISPCNT',32,4096),('REG_POWCNT1',16,772)]:
        assert f'#define {name} (*(volatile u{bits} *)(host_io+{offset}))' in header

def texture_port(body):
    """Match only the complete EUR 0200ce5c body, including both register widths."""
    src=Path('../src/main/func_0200ce5c.c').read_text()
    expected=src[src.index('{',src.index('void func_0200ce5c(')):].rstrip()
    if body!=expected:
        return body,'original'
    for old,new,count in [
        ('obj->flag','obj->material.b10',1),('s->b0','s->a',1),
        ('s->w4','s->h4',2),('s->w6','s->h6',2),
        ('t->a','t->b49',2),('t->b)','t->b4a)',2),
        ('*(volatile unsigned int *)0x040004a8','*(volatile u32 *)(host_io + 0x4a8)',2),
        ('*(volatile unsigned int *)0x04000488','*(volatile u32 *)(host_io + 0x488)',1),
        ('(mode << 30)','((u32)mode << 30)',1),
        ('((unsigned short)(short)y << 16)','((u32)(unsigned short)(short)y << 16)',1)]:
        assert body.count(old)==count,(old,body.count(old))
        body=body.replace(old,new)
    return body,'scene-texture'

def rewrite(module,body,name=None):
    if module=='main' and name=='func_0200ce5c':
        return texture_port(body)
    ov=int(module[-3:]) if module.startswith('overlay') else None
    facts=[]
    def change(old,new,rule,expr=None,typ=None):
        nonlocal body
        pattern=r'(?m)^([ \t]*)'+re.escape(old)+r'(?=[ \t]*(?:$|/\*))'
        if len(re.findall(pattern,body))!=1:
            return
        if expr:
            new=f'_Static_assert(__builtin_types_compatible_p(__typeof__({expr}),{typ}),"owner"); '+new
        body=re.sub(pattern,lambda m:m[1]+new,body)
        facts.append(rule)
    if ov in CARDS:
        dst=CARDS[ov] if ov!=14 else 'gOv014_Scene.gameText'
        change(f'CardData_SetWork({CARDS[ov]});',f'pc_bind_card_tables(&{dst});','scene-card',dst,'DuelCardTables')
    if ov==8:
        change('PackText_SetWork(gOv008_Shop.packText);','PackText_SetWork(&gOv008_Shop.packText);',
               'scene-pack','gOv008_Shop.packText','PcPackTables')
    if ov in ALLOCATORS:
        dst=ALLOCATORS[ov]
        change(f'NNS_FndInitAllocatorForExpHeap(&{dst}, data_02104f1c.heap, 4);',
               f'scene_init_allocator(&{dst}, PC_SCENE_HEAP, 4);','scene-heap',dst,'Allocator')
    for old,new in REG.items():
        pattern=r'(?m)^([ \t]*)'+re.escape(old)+r'(?= (?:&=|\|=|=(?!=)) )'
        body,n=re.subn(pattern,lambda m:m[1]+new,body)
        if n and 'scene-port' not in facts:
            facts.append('scene-port')
    return body,'+'.join(facts) or 'original'

if __name__=='__main__':
    check()
    s=Path('../src/main/func_0200ce5c.c').read_text()
    body=s[s.index('{',s.index('void func_0200ce5c(')):].rstrip()
    assert rewrite('main',body,'func_0200ce5c')[1]=='scene-texture'
    for item in ('obj->flag','s->w4','0x04000488','mode << 30'):
        assert texture_port(body.replace(item,'other'))[1]=='original'
    for ov,lines in [(8,['CardData_SetWork(gOv008_Shop.gameText);','PackText_SetWork(gOv008_Shop.packText);']),
                     (12,['NNS_FndInitAllocatorForExpHeap(&gOv012_Room.allocator, data_02104f1c.heap, 4);'])]:
        for line in lines:
            assert rewrite(f'overlay{ov:03}',line)[1]!='original'
            for bad in [line.replace('gOv','other'),line.replace(');',' + 1);'),'return '+line]:
                assert rewrite(f'overlay{ov:03}',bad)==(bad,'original')
            assert rewrite('overlay021',line)==(line,'original')
    for src,dst in REG.items():
        assert rewrite('main',src+' &= mask;')[0]==dst+' &= mask;'
        for bad in [src+'0 = x;',src+' == 4;',src.replace('*','')+' = x;','p = '+src+';']:
            assert rewrite('main',bad)==(bad,'original')
    print('scene owners and register widths: 7 positive, 28 negative')
