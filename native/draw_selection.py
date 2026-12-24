"""Validate EUR dispatch entries before using their native implementations."""
from pathlib import Path
import re,struct
from overlay_paths import OverlayPaths
from script_assets import once

root=Path('../src/overlay002')
out=Path('build')
def source(n):
    return (root/(n+'.c')).read_text(encoding='utf-8-sig').replace('"ov002_core.h"','"../src/overlay002/ov002_core.h"')
def emit(n,s):
    (out/('select-'+n+'.c')).write_text('#include <stdlib.h>\n#include <stdio.h>\n'+s)
def fail(msg):
    return '{fprintf(stderr,"Unbound selection '+msg+'\\n");abort();}'

def generate(rom):
    bank=OverlayPaths(rom,2)
    cfg=Path('../config/eur/arm9/overlays/ov002')
    addresses={name:int(addr,16) for name,addr in re.findall(
        r'^(\w+) kind:function\(arm,.*? addr:(0x\w+)',(cfg/'symbols.txt').read_text(),re.M)}
    def rows(name,count,fields,ptr,folder=''):
        table=source(folder+'data_ov002_'+name)
        entries=re.findall(r'^\s*\{\s*([\w, ]+)\s*\},?',table,re.M)
        if len(entries)!=count:raise ValueError((name,len(entries)))
        for i,line in enumerate(entries):
            values=[x.strip() for x in line.split(',')]
            if len(values)!=fields:raise ValueError(line)
            for j,val in enumerate(values):
                a=int(name,16)+4*(i*fields+j)
                v=struct.unpack_from('<I',bank.data,a-bank.base)[0]
                want=addresses[val] if j>=ptr and val!='0' else int(val,0)
                if v!=want or (j>=ptr and bank.refs.get(a,0)!=v):raise ValueError((name,i,j,val))
            yield values
    # Only list callbacks explicitly ported here are callable. Lookup still
    # uses all 391 keys and the original binary search. Guard both callers.
    entries=list(rows('022cad34',391,2,1,'data/'))
    supported={'func_ov002_02259b4c','Ov002_ListCardsForBigEye','func_ov002_022483ac'}
    if not supported.issubset({r[1] for r in entries}):raise ValueError('list callbacks')
    data=['#include "game/ov002_card_tables.h"','extern CardListFunction '+','.join(sorted(supported))+';',
          'CardListEntry data_ov002_022cad34[391]={']
    for key,fn in entries:
        data.append('{'+key+','+(fn if fn in supported else 'NULL')+'},')
    emit('lists','\n'.join(data)+'\n};\n')
    for name in ('Ov002_ListCards','Ov002_CountListableCards'):
        s=source(name)
        check='if (idx>=0 && !data_ov002_022cad34[idx].function) '+fail('list callback')
        emit(name,once(s,'    if (idx >= 0)','    '+check+'\n    if (idx >= 0)'))
    # Only identity is consumed for actions in 02259b4c. Keep the real
    # EUR action address rather than coercing 3-argument functions to 2.
    entries=list(rows('022c819c',27,4,2))
    tests=sorted({r[2] for r in entries})
    s=source('func_ov002_02259b4c')
    s=once(s,'int (*action)(int, unsigned int);','u32 action;')
    s=once(s,'.action != func_ov002_02259a40)',f'.action != {addresses["func_ov002_02259a40"]}u)')
    items=[]
    for fn in tests:
        body=source(fn)
        if fn=='func_ov002_02259914':
            body=once(body,'(int)data_ov002_022cf16c','data_ov002_022cf16c')
        body=body.replace('func_ov002_021fd81c(unsigned int packed, int b','func_ov002_021fd81c(unsigned int packed, unsigned short b').replace('func_ov002_021fd81c(unsigned int a, unsigned int b','func_ov002_021fd81c(unsigned int a, unsigned short b')
        arg='unsigned int' if fn=='func_ov002_022598ec' else 'int'
        items.append('extern int '+fn+'(int,'+arg+');')
        if arg!='int':
            items.append('static int checked_'+fn+'(int a,int b){return '+fn+'(a,b);}')
        emit(fn,body)
    items.append('static const Entry data_ov002_022c819c[]={')
    for key,zone,fn,act in entries:
        items.append('{%s,%s,%s,%du},'%(key,zone,('checked_' if fn=='func_ov002_022598ec' else '')+fn,addresses[act]))
    emit('offers',once(s,'extern Entry data_ov002_022c819c[];','\n'.join(items)+'\n};'))
    # Search packed records in the four original tables. Translating only
    # the callback being used avoids widening the EUR record stride.
    tables=['#include <stdint.h>']
    for addr,n in [('022c357c',812),('022c08c4',477),('022be1ac',193),('022bf3c4',224)]:
        table=list(rows(addr,n,6,1))
        if [int(r[0],0) for r in table]!=sorted(set(int(r[0],0) for r in table)):raise ValueError(addr)
        tables.append('const Record data_ov002_'+addr+'[]={')
        for key,*fns in table:
            tables.append('{'+key+',{'+','.join(str(addresses.get(fn,0)) for fn in fns)+'}},')
        tables.append('};')
    lookup=source('func_ov002_02257464')
    lookup=lookup.replace('extern Record data_', 'extern const Record data_').replace('Record *func_', 'const Record *func_').replace('    Record *table;', '    const Record *table;')
    emit('index',lookup+'\n'+'\n'.join(tables)+'\n')
    activate(addresses)
    menu()
    controls()

def activate(addresses):
    s=source('Ov002_CanActivateEffect')
    i=s.index('typedef struct')
    j=s.index('int Ov002_CanActivateEffect(void')
    # The original scratch slot is four bytes. The two callbacks below
    # do not read it, but preserve the pointer over nested native calls.
    head='''
typedef struct { unsigned char pad[0x48c]; unsigned handle; unsigned char tail[0x130]; int field_5c0; } data_ce288_t;
_Static_assert(__builtin_offsetof(data_ce288_t,field_5c0)==0x5c0,"event flag");
extern data_ce288_t data_ov002_022ce288;
extern char data_ov002_022cf16c[];
static void *current;
typedef struct { unsigned id,resolve,field_8,field_c,start,choose; } result_02257b48_t;
extern const result_02257b48_t *func_ov002_02257464(void *p);
'''
    supported=['Ov002_CanActivateLastWill','func_ov002_02203580']
    for name in supported:
        body=source(name)
        if name=='func_ov002_02203580':
            body=once(body,'struct Self02203580 *self, int param2','struct Self02203580 *self, void *param2')
        else:
            body=once(body,'struct Self *self, int arg','struct Self *self, void *arg')
            body=once(body,'func_ov002_021ff3bc(self, arg)','func_ov002_021ff3bc(self, 0)')
        if 'void *param2' not in body and 'void *arg' not in body:raise ValueError(name)
        emit(name,body+'\nint native_'+name+'(void *p,void *q){return '+name+'(p,q);}\n')
        head+='extern int native_'+name+'(void *,void *);\n'
    head+='static int dispatch(unsigned addr,void *p,void *q){switch(addr){\n'
    for name in supported:
        head+=f'case {addresses[name]}u:return native_{name}(p,q);\n'
    head+='default:fprintf(stderr,"Unbound activation %08x\\n",addr);abort();}}\n'
    s=s[:i]+head+s[j:]
    s=once(s,'    result_02257b48_t *result;', '    const result_02257b48_t *result;')
    s=s.replace('data_ov002_022ce288.field_48c','current')
    s=once(s,'saved = current;','if(data_ov002_022ce288.handle) '+fail('packed event owner')+'\n    saved = current;')
    s=once(s,'result->field_c(p, q)','dispatch(result->field_c,p,q)')
    s=once(s,'    current = p;\n    i = 0;', '    '+fail('slot fit')+'\n    i = 0;')
    s=s[:s.index('    i = 0;')]+s[s.index('ret1:\n'):]
    emit('activation',s)


def menu():
    s=source('func_ov002_02259420')
    start=s.index('    case 2: case 3:')
    s=s[:start]+'    default: '+fail('other selection mode')+'\n'+s[s.rindex('    }\n    return 0;'):]
    emit('zones',s)
    graphics('022a822c','graphics')
    graphics('022a8530','opponent')
    widths()

def graphics(code,name):
    s=source('func_ov002_'+code)
    s=s.replace('int File_Load','void *File_Load').replace('Task_Invoke(int a)','Task_Invoke(void *a)').replace('int unused0','char *unused0')
    s=once(s,'u8 buf[0x28];','_Alignas(void *) u8 buf[48];')
    s=once(s,'int h;','void *h;')
    s=once(s,'*(int *)(buf + 0x0)','*(void **)(buf + 0x0)')
    for eur,host in [(0x10,0x14),(0x14,0x18),(0xc,0x10)]:
        s=s.replace('buf + '+hex(eur),'buf + HOST'+hex(host))
    if code=='022a8530':
        s=once(s,'OS_SPrintf(sprintf_buf, data_ov002_022cc364);','if ((unsigned)snprintf(sprintf_buf,sizeof sprintf_buf,"%s",data_ov002_022cc364)>=sizeof sprintf_buf) abort();')
    emit(name,s.replace('HOST0x','0x'))

def widths():
    import hand_width
    for n in ('func_ov002_0226db7c','func_ov002_0226f4dc','func_ov002_0226e6e0','Ov002_CountFreeMonsterZonesFor'):
        emit(n,hand_width.selection(root/(n+'.c'),source(n)))

def controls():
    main=root.parent/'main'
    s=source('func_ov002_022a74e0')
    s=once(s,'022a6fec(int,int,int)','022a6fec(void *,int,int)')
    s=s.replace('022a6fec((int)board','022a6fec(board')
    emit('keypad',s)
    emit('column',once(source('func_ov002_022a6fec'),'022a6fec(s32 a','022a6fec(void *a'))
    emit('touch',once(source('func_ov002_022a8694'),'022a8694(int unused0)','022a8694(char *unused0)'))
    emit('signed',once(source('Ov002_CountEnabledCardsWithCounter'),'unsigned char *row;','char *row;'))
    s=source('func_ov002_022b52e4')
    s=once(s,'OS_SPrintf(name, data_ov002_022ccbc8, idx);','if ((unsigned)snprintf(name,sizeof name,data_ov002_022ccbc8,idx)>=sizeof name) abort();')
    emit('focus',s)
    # Card text with no visible card still clears the original animation
    # cells. Active pages must wait for the text renderer.
    s=(main/'CardText_SetCard.c').read_text()
    s=s[:s.index('    Text_SetLanguage(gSave.mode);')]+'    '+fail('card page')+'\n}\n'
    emit('clear',s.replace('extern int Layer_GetMap','extern void *func_0201d4b4').replace('Layer_GetMap(', 'func_0201d4b4('))
    s=(main/'func_0202d1d8.c').read_text()
    table=(main/'data_020bea2c.c').read_text().split('const FramesAndTypes data_020bea2c = {')[1].split('},')[0]
    if len(re.findall(r'-?\d+',table))!=20:raise ValueError('frames')
    s=once(s,'extern Table data_020bea2c;', 'static const Table data_020bea2c={'+table+'}};')
    s=s.replace('extern int Layer_GetMap','extern unsigned char *func_0201d4b4').replace('Layer_GetMap(', 'func_0201d4b4(')
    emit('animation',s)
    emit('page',once((main/'CardText_TurnPage.c').read_text(),'CardText_StartPage(1);',fail('next page')))

if __name__=='__main__':
    import sys
    generate(Path(sys.argv[1]).read_bytes())
