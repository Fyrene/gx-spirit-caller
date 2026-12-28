"""Audit only: non-affine SpriteList_AddCell callers with eight-byte NCER entries."""
from pathlib import Path
import re
import sys
import struct

def nitro(rom,suffix):
    sys.path.insert(0,str(Path(__file__).resolve().parents[1]))
    from prepare import unpack
    fnt,_,fat=struct.unpack_from('<III',rom,64)
    def walk(folder,prefix):
        pos,index=struct.unpack_from('<IH',rom,fnt+folder*8)
        pos+=fnt
        while rom[pos]:
            length=rom[pos]&127
            directory=rom[pos]&128
            name=rom[pos+1:pos+length+1]
            pos+=1+length
            if directory:
                if prefix or name in (b'Bustup',b'CharaMake',b'Map',b'janken',b'Getpack',b'MyRoom'):
                    yield from walk(struct.unpack_from('<H',rom,pos)[0]&4095,prefix+name+b'/')
                pos+=2
            else:
                if name.lower().endswith(suffix):
                    start,end=struct.unpack_from('<II',rom,fat+index*8)
                    data=rom[start:end]
                    if data[0]==16:
                        data=unpack(data)
                    yield prefix+name,data
                index+=1
    yield from walk(0,b'')

def banks(rom):
    assert '#define CELL_SIZE 8\n' in Path('../include/game/scene2d.h').read_text()
    cells=dict(nitro(rom,b'ncer'))
    assert len(cells)==164
    for data in cells.values():
        assert data[:4]==b'RECN' and data[16:20]==b'KBEC' and data[26]&1==0

def lower(line):
    args=[x.strip() for x in line.split(',')]
    if len(args)!=12:
        return
    eng,cell,xy,idx,dbl,matrix,order,pri,pic,pal,mode,mosaic=args
    if (eng not in ('ENGINE_MAIN','ENGINE_SUB','engine') or mode not in ('0','mode')
            or dbl!='0' or matrix!='0' or mosaic!='0'):
        return
    if idx!='0' and (idx,cell,xy)!=('(u16)i','portrait->sprites[i]->cell','&position.x'):
        return
    owner=re.fullmatch(r'([\w.\[\]\->]+)->cell(?: \+ (cell \* )?CELL_SIZE)?',cell)
    if not owner or '--' in cell:
        return
    offset='cell' if owner[2] else '1' if '+' in cell else '0'
    prefix=''
    if xy in ('&position->x','&position.x'):
        prefix='int xy[2] = {'+xy[1:]+', '+xy[1:-1]+'y}; '
        xy='xy'
    elif xy!='position':
        return
    args=[eng,owner[1],offset,xy,order,pri,pic,pal]
    fn='pc_submit_cell'
    if mode!='0':
        fn+='_mode'
        args.append(mode)
    return prefix+fn+'('+', '.join(args)+');'

def rewrite(body,module):
    if module not in ('overlay000','overlay003','overlay008','overlay011','overlay012',
                      'overlay014','overlay017','overlay019') or 'SpriteList_AddCell(' not in body:
        return body,'original'
    original=body
    if module=='overlay003':
        src='janken->figures[side].sprites[part][animation]->cell'
        if body.count('firstCell')==3 and 'firstCell = '+src+';' in body:
            body=body.replace('int firstCell;','').replace('firstCell = '+src+';','')
            body=body.replace('firstCell + cell * CELL_SIZE',src+' + cell * CELL_SIZE')
        for expr in ['x','y','janken->figureX','janken->figureX - 56']:
            if expr=='y' and 'int y = 96;' in body:
                continue
            body=body.replace('FX('+expr+')','('+expr+') * 4096')
        if 'janken' not in body:
            body='{ (void)janken;'+body[1:]
    def call(m):
        text=lower(m[1])
        return text if text else m[0]
    body=re.sub(r'(?m)^[ \t]*SpriteList_AddCell\(([^;{}]+)\);',call,body)
    if 'SpriteList_AddCell' in body:
        return original,'original'
    return body,'sprite-owner'

if __name__=='__main__':
    args=['ENGINE_MAIN','sprite->cell','position','0','0','0','order','priority','pic','pal','mode','0']
    for i,bad in [(0,'invalid'),(1,'sprite->cell + 16'),(2,'other'),(3,'i++'),(4,'1'),
                  (5,'matrix'),(10,'3'),(11,'1')]:
        altered=args.copy()
        altered[i]=bad
        assert lower(', '.join(altered)) is None
    assert lower(', '.join(args))=='pc_submit_cell_mode(ENGINE_MAIN, sprite, 0, position, order, priority, pic, pal, mode);'
    banks(Path(sys.argv[1]).read_bytes())
    print('164 solo NCER banks, 8-byte stride and eight negative controls')
