"""Compile the entire state 52 function for an isolated overlay-request test.

The callbacks in the ROM are identifiers, never executable host addresses.
The host stops at the request. It does not call a replacement scene.
"""
from pathlib import Path
import re,struct

def generate(image,base):
    main=Path('../src/main')
    cfg=Path('../config/eur/arm9')
    src=(main/'Duel_RunScene.c').read_text()
    refs=(cfg/'relocs.txt').read_text()
    meta=re.search(r'^Duel_RunScene kind:function\(arm,size=(0x\w+)\) addr:(0x\w+)',(cfg/'symbols.txt').read_text(),re.M)
    start,size=int(meta[2],16),int(meta[1],16)
    entries=[]
    for key in sorted(set(re.findall(r'Overlay_Request\(\d+,-?\d+,\(int\)(\w+)\);',src))):
        module=int(re.search(r'(?:Ov|ov)(\d{3})_',key)[1])
        syms=(cfg/'overlays'/f'ov{module:03d}'/'symbols.txt').read_text()
        addr=int(re.search(r'^'+key+r' kind:function\(arm,.*? addr:(0x\w+)',syms,re.M)[1],16)
        loads=[int(a,16) for a in re.findall(r'^from:(0x\w+) kind:load to:'+hex(addr).replace('0x','0x0')+r' module:overlay\('+str(module)+r'\)',refs,re.M)]
        if not any(start<=a<start+size and struct.unpack_from('<I',image,a-base)[0]==addr for a in loads):
            raise ValueError(('unexpected scene relocation',key))
        entries.append(f'static OverlayEntry entry_{key}={{{module},{addr:#x}}};')
        src=src.replace('(int)'+key,'&entry_'+key)
    if len(entries)!=6:raise ValueError('overlay targets')
    mem=(main/'Memory_Init.c').read_text()
    request=mem[mem.index('typedef struct { int cur0'):mem.index('typedef struct { int id;')]
    request+=mem[mem.index('void Overlay_Request('):mem.index('/* Does the change')]
    src=src.replace('extern void Overlay_Request(int,int,int);',request)
    src=src.replace('extern int CardData_SetWork(int);','').replace('int temp[15];','DuelCardTables temp;')
    src=src.replace('CardData_SetWork((int)temp);','CardData_SetWork(&temp);')
    src=src.replace('extern int Deck_GetFile','extern const char *Deck_GetFile').replace('Deck_Load(Out *,int)','Deck_Load(Out *,const char *)')
    # These two services have no provider in the isolated test. Use explicit
    # late binding rather than a fake success for link play or a scene pop.
    src=src.replace('int Duel_RunScene(void) {','''#define Link_IsConnected() require_scene_service(connected,"Link_IsConnected")()
#define Scene_ReturnToPrevious() require_scene_service(previous,"Scene_ReturnToPrevious")()
_Static_assert(offsetof(State,ba0)==0xba0 && offsetof(State,c48)==0xc48,"scene offsets");
_Static_assert(sizeof(Out)==264 && offsetof(Save,a7c)==0xa7c,"deck and save");
int Duel_RunScene(void) {''')
    src+='''
int scene_request_matches(int a,int b,int module,unsigned key) {
    OverlayEntry *p=data_02104f1c.start;
    return data_02104f1c.pending && data_02104f1c.cur0==a && data_02104f1c.cur1==b &&
           p && p->module==module && p->address==key;
}
'''
    Path('build/duel-scene.c').write_text('''#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include "duel_card_tables.h"
typedef struct { int module; unsigned address; } OverlayEntry;
typedef int (*SceneService)(void);
static SceneService connected,previous;
static SceneService require_scene_service(SceneService fn,const char *name) {
    if (!fn) { fprintf(stderr,"Unbound scene service %s\\n",name); abort(); }
    return fn;
}
'''+ '\n'.join(entries)+'\n'+src)
    # The link dispatch switch consumes a single scalar, never a pointer.
    link=(main/'func_02032634.c').read_text().replace('void *data_0219b2b8','int data_0219b2b8').replace('void *func_02032634','int func_02032634')
    Path('build/link-kind.c').write_text(link)
