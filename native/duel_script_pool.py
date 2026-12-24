"""Kind 3 script pool. Use the PC owner's actual C view for every stride."""
from pathlib import Path
import script_layout,script_card

def generate(main,out,once,object_source):
    # Share S8 with Object3d_Init. The old linker labels are interior
    # halfwords, not two independent globals.
    start=object_source.index('typedef struct {')
    end=object_source.index('S8 gObject3dState;')
    obj=object_source[start:end]
    (out/'duel-object-state.h').write_text(obj+'extern S8 gObject3dState;\n')
    pool=(main/'func_02024430.c').read_text()
    runner=(main/'func_02024630.c').read_text()
    first=runner.index('typedef unsigned int u32;')
    last=runner.index('typedef struct { int type,id,mode; } Query;')
    types=runner[first:last]
    types=once(types,'u32 *pc; int timer; char pad8[0x64];',script_layout.prefix()+'int pad68;')
    types=once(types,'typedef struct { u32 a,b,c; } Entry;', '')
    types=script_card.adapt(types,once)
    pool=once(pool,'typedef struct { int active; char rest[0x168]; } Entry;',types+'typedef Obj Entry;')
    pool=once(pool,'typedef struct { Entry *entries; int count; } Pool;', '')
    pair=(main/'func_02026f78.c').read_text()
    decl,body=pair.split('extern Pair78 data_0219a914[];')
    body=body[body.index('int func_02026f78('):]
    body=once(body,'Pair78 *entry = data_0219a914;', 'Pair78 *entry = data_0219a8ec.pairs;')
    body=once(body,'gObject3dState = entry->a;', 'gObject3dState.f0 = entry->a;')
    body=once(body,'data_02186aee = t;', 'gObject3dState.f6 = t;')
    pool=once(pool,'extern Blob020be754 data_020be754;', '''#include <stddef.h>
#include <string.h>
#include "duel-object-state.h"
extern const unsigned char data_020be754[40];
'''+decl+'''
typedef struct {
    Entry *entries;
    int count;
    Work0219a8f4 work;
    Pair78 pairs[3];
    unsigned short counter, pad;
} Pool;
_Static_assert(offsetof(S8,f6)==6 && offsetof(Pool,pairs)==offsetof(Pool,work)+32 &&
    offsetof(Pool,counter)==offsetof(Pool,pairs)+12 && sizeof(Entry)%4==0,"kind 3 layout");''')
    pool=once(pool,'extern Work0219a8f4 data_0219a8f4;', '')
    pool=once(pool,'extern int func_02026f78(void *a0);','extern int func_02026f78(int *);')
    pool=once(pool,'blob = data_020be754;', 'memcpy(&blob,data_020be754,sizeof blob);')
    pool=once(pool,'&data_0219a8f4;', '&pool->work;')
    pool=once(pool,'pool, 0x38','pool, sizeof *pool')
    pool=once(pool,'Task_PostLocked(size, 4, 0)','Task_PostLocked(size, _Alignof(Entry), 0)')
    pool=once(pool,'func_02026f78(&blob);','func_02026f78(blob.w);')
    pool=once(pool,'*(unsigned short *)((char *)&data_0219a8ec + 0x34)','data_0219a8ec.counter')
    pool=once(pool,'Entry *func_02024574(int value)','Entry *func_02024574(u32 *value)')
    if pool.count('.active')+pool.count('->active')!=3:raise ValueError('script PC')
    pool=pool.replace('.active','.pc').replace('->active','->pc')
    # Release calls into unported object teardown. Keep it inaccessible.
    pool=once(pool,'int func_020244e8(void)','static int func_020244e8(void)')
    (out/'duel-card-pool.c').write_text(pool+'\n'+body+'''
_Static_assert(offsetof(Obj,values)==12 && offsetof(Obj,w6c)==152,"script value offset");
int duel_card_pool_ready(void) {
    Pool *p=&data_0219a8ec;
    return p->work.byte0==5 && p->work.half4==128 && p->work.half6==128 &&
        p->pairs[0].a==gObject3dState.f0 && p->pairs[0].b==gObject3dState.f6 &&
        p->pairs[1].a==64 && p->pairs[2].a==64 && !p->counter;
}
'''+script_card.generate(main,out,once))

def lights(main,out,once):
    # The context used by the light command runner owns both PC and slots.
    # The initializer's 0x68 offset is correct only with a 32-bit PC.
    runner=(main/'func_020240bc.c').read_text()
    context=runner[runner.index('typedef struct { short x'):runner.index('extern int ScriptObject_RunCommand')]
    context=once(context,'unsigned int *pc;\n    int ticks;\n    char pad[0x60];',script_layout.prefix('ticks'))
    run=runner[runner.index('int func_020240bc('):]
    run=once(run,'func_02024368((Obj *)o);','func_02024368(o);')
    run=once(run,'            o->slots[index].v = v;', '            if ((unsigned)index>=4) abort(); o->slots[index].v = v;')
    run=once(run,'            o->slots[index].color =', '            if ((unsigned)index>=4) abort(); o->slots[index].color =')
    run=once(run,'        }\n        if (o->pc != start)', '        default: abort();\n        }\n        if (o->pc != start)')
    init=(main/'func_02024368.c').read_text()
    init=once(init,'char pad0[0x68];','_Alignas(Context) char pad0[offsetof(Context,slots)];')
    init=once(init,'short a, b, c;\n} Tri;', 'short a, b, c;\n} LightTri;')
    init=init.replace('(Tri *)','(LightTri *)')
    init=once(init,'int func_02024368(Obj *o) {','int func_02024368(Context *entry) {\n    Obj *o=(Obj *)entry;')
    pool=(main/'func_02023f7c.c').read_text()
    pool=once(pool,'typedef struct { int active; char rest[0x84]; } Entry;', 'typedef Context Entry;')
    pool=once(pool,'Task_PostLocked(size, 4, 0)','Task_PostLocked(size, _Alignof(Entry), 0)')
    pool=once(pool,'Entry *func_02024024(int value)','Entry *func_02024024(unsigned *value)')
    if pool.count('active')!=2:raise ValueError('light PC')
    pool=pool.replace('active','pc')
    close=(main/'func_020240a0.c').read_text()
    close=once(close,'int *p','unsigned **p')
    (out/'duel-light-pool.c').write_text('#include <stddef.h>\n'+context+init+pool+close+'''
#include <stdlib.h>
extern int ScriptObject_RunCommand(Context *);
extern int ScriptObject_ReadOperand(void *,int,int);
_Static_assert(offsetof(Context,slots)==144,"native context");
'''+run+'''
_Static_assert(offsetof(Context,slots)==offsetof(Obj,v) && sizeof(Obj)==sizeof(Context),"light data");
int duel_light_ready(Context *p) {
    for (int i=0;i<4;i++) {
        short xyz[3]={p->slots[i].v.x,p->slots[i].v.y,p->slots[i].v.z};
        for (int j=0;j<3;j++)
            if (xyz[j]!=(data_020be73c.v[3*i+j]>0?2365:-2365)) return 0;
        if (p->slots[i].color!=data_020be724.v[i]) return 0;
    }
    return 1;
}
''')

def dispatcher(main,player,once):
    # The two C script headers contain native ScriptPart pointers. Their
    # terminator is checked in duel_script_data_load, not overlaid on the
    # high byte of a pointer. Command streams remain packed separately.
    player=once(player,'void *ptr; int unk;', 'void *ptr; const void *unk;')
    player=once(player,'extern int Script_CreateObjects(void *slot, unsigned *p);',
        '''typedef struct { const void *commands; unsigned kind; } NativePart;
extern const NativePart *duel_script_parts(unsigned,unsigned *);
extern void *func_02024024(const void *);
extern void *func_02024574(const void *);
extern unsigned *duel_script_header(unsigned);
extern void *func_020234f8(const void *);
static int create_parts(Slot *,const NativePart *,unsigned);''')
    player=once(player,'static void *Script_Open(unsigned *script)', 'void *Script_Open(unsigned *script)')
    player=once(player,'    slot = &player->slots[i];', """    unsigned count,index;
    for (index=0;index<80;index++) if (script==duel_script_header(index)) break;
    if (!script || i>=8 || index==80 || func_020211a4(1)!=0 || func_020211a4(2)==0) return 0;
    const NativePart *parts=duel_script_parts(index,&count);
    if (!parts) return 0;
    for (unsigned j=0;j<count;j++) if (parts[j].kind<1 || parts[j].kind>3) return 0;
    slot = &player->slots[i];""")
    player=once(player,"""        if (func_020211a4(2) == 0) {
            func_02026fd8(player->sizes[4]);
            func_020285bc(player->sizes[5]);
        }""","""        /* Option 2 was checked before allocation. */""")
    player=once(player,'slot->count = Script_CreateObjects(slot, script);', """slot->count = create_parts(slot,parts,count);
            if (slot->count!=(int)count) return 0;
            for (unsigned j=0;j<count;j++) if (!slot->entries[j].ptr) return 0;""")
    start=(main/'Script_Start.c').read_text()
    start=start[start.index('int Script_Start('):]
    start=once(start,'int *p','Slot *p')
    start=once(start,'int *q = (int *)data_02194340;', 'int *q = &data_02194340.state;')
    start=once(start,'p[1] == 0','!p || !p->script')
    start=once(start,'p[0] &= ~1;', 'p->flag0 = 0;')
    s=(main/'Script_CreateObjects.c').read_text()
    s=s[s.index('int Script_CreateObjects('):]
    s=once(s,'int Script_CreateObjects(char *base, unsigned *list)', 'static int create_parts(Slot *base, const NativePart *list, unsigned count)')
    s=once(s,'Rec *r;', 'Entry *r;')
    s=once(s,'unsigned *p;', 'const NativePart *p;')
    s=once(s,'r = (Rec *)(base + 0x18);','r = base->entries;')
    s=once(s,'    p++;','    if (!list || count>128) return -1;')
    s=once(s,'unsigned w = *p;', 'if (p==list+count) break;\n        const void *w = p->commands;')
    s=once(s,'if ((w >> 24) == 0xf0) {\n            break;\n        }','if (!w) return -1;')
    s=once(s,'p[1];','p->kind;')
    s=once(s,'p += 2;', 'p++;')
    for kind,fn in [(0,'02021c30'),(4,'020270d0'),(5,'02028790'),(6,'0202a27c')]:
        s=once(s,f'r->result = func_{fn}(r->arg);\n            break;',f'return -1; /* func_{fn} not bound */')
    s=s.replace('r->arg','r->unk').replace('r->result','r->ptr').replace('r->kind','r->type')
    find=(main/'Script_FindObject.c').read_text()
    find=find[find.index('int Script_FindObject('):]
    find=once(find,'int Script_FindObject(Obj *o','void *Script_FindObject(Slot *o')
    for a,b in [('o->n','o->count'),('Ent *e = &o->ents','Entry *e = &o->entries'),('e->key','e->type'),('e->val','e->ptr')]:
        find=once(find,a,b)
    current=(main/'Script_GetCurrent.c').read_text()
    find+='\n'+current[current.index('Slot *Script_GetCurrent('):]
    callback=(main/'Script_SetCloseCallback.c').read_text()
    callback=once(callback,'void *p, int b, int c','Slot *p, void (*b)(void *), void *c')
    callback=once(callback,'*(int *)((char *)p + 0xc) = b;', 'p->callback = b;')
    callback=once(callback,'*(int *)((char *)p + 0x10) = c;', 'p->arg = c;')
    start+='\n'+find+'\n'+callback+'\n'+script_layout.request(main,once)
    return player+'\n'+s+'\n'+start+'''
void *duel_script_entry(unsigned slot,unsigned part) {
    Player *player=&data_02194340;
    if (player->state!=1 || player->users!=2 || slot>=2) return 0;
    Slot *p=&player->slots[slot];
    unsigned count;
    const NativePart *parts=duel_script_parts(slot,&count);
    if (p->script!=duel_script_header(slot) || p->flag0 || p->count!=(int)count ||
        part>=count || p->entries[part].type!=parts[part].kind ||
        p->entries[part].unk!=parts[part].commands) return 0;
    return p->entries[part].ptr;
}
'''
