"""Adapt only the typed address boundaries of the EUR card readers."""
from pathlib import Path
import struct

def generate(image,base,rom,read_file):
    main=Path('../src/main')
    files={}
    for addr in (0x020c6a4c,0x020c6b58):
        name=image[addr-base:addr-base+64].split(b'\0')[0].decode('ascii')
        if '"'+name+'"' not in (main/'data'/f'data_{addr:08x}.c').read_text(): raise ValueError(name)
        path=name.replace('#','F')
        raw=read_file(rom,path)
        files[path]=raw
        Path('build',Path(path).name).write_bytes(raw)
    offsets=[v for _,v in struct.iter_unpack('<II',read_file(rom,'bin/CARD_Indx_F.bin'))]
    if len(offsets)!=1461 or offsets[-1]>len(files['bin/CARD_Desc_F.bin']) or any(
            not 0<=b-a<=1024 for a,b in zip(offsets,offsets[1:])): raise ValueError('description spans')
    if len(files['monmini/monmini_index.bin'])!=614*12:raise ValueError('picture index')

def adapt(s):
    pairs=[
        ('extern int CardData_SetWork(int);','#include "duel_card_tables.h"'),
        ('extern void MonsterPicture_SetWork(int);','extern void MonsterPicture_SetWork(void **);'),
        ('extern int data_ov002_022d0f3c, data_ov002_022d0f78;',
         'extern DuelCardTables duelCardWork;\nextern void *duelPictureIndex;'),
        ('(int)&data_ov002_022d0f3c','&duelCardWork'),
        ('(int)&data_ov002_022d0f78','&duelPictureIndex')]
    for a,b in pairs:
        if s.count(a)!=1: raise ValueError(a)
        s=s.replace(a,b)
    return s
