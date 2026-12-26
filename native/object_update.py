"""Adapt the original deferred destructor, animation control and tick callers."""
def generate(main,out,once):
    def src(n):return (main/('func_0200'+n+'.c')).read_text()
    for n,field,slot in [('f13c','88','8c'),('f2ac','90','94'),('f4b4','98','a0'),('f684','a4','a8')]:
        s=src(n)
        a=s.rindex('typedef struct',0,s.index('int func_0200'+n))
        s=s[:a]+s[s.index('int func_0200'+n):]
        s=s.replace('Obj *o','Context *o').replace('o->entries','((Entry *)o->f'+slot+')')
        s=s.replace('o->data','((Data *)o->f'+field+')').replace('o->count','((unsigned *)o->f'+field+')')
        if n=='f4b4':s=s.replace('char pad6[10];','char pad6[18];')
        if n=='f684':s=s.replace('char pad6[6];','char pad6[10];')
        (out/('object-'+n+'.c')).write_text('#include "pc/script-model.h"\n'+s)
    s=(main/'Object3d_Update.c').read_text()
    a=s.index('typedef struct Obj {')
    b=s.index('extern int func_0200f13c')
    u=src('dd58')
    u=u[u.index('void func_0200dd58('):].replace('Obj_0200dd58','Context')
    u=u.replace('a->field_60.count','a->releaseCount').replace('a->cb_58','a->release').replace('a->arg_5c','a->self').replace('0x284','sizeof *a')
    v=src('f01c')
    v=v[v.index('int func_0200f01c('):].replace('Obj *o','Context *o')
    control=src('f044')
    control=control[control.index('int func_0200f044('):].replace('Obj_0200f044 *o','Context *o')
    for name in ('b1','b2','b3','b4','on','f5','val'):
        control=control.replace('o->'+name,'o->simpleflags.'+{'f5':'loop','val':'value'}.get(name,name))
    s='''#include "pc/script-model.h"
#include "duel-object-state.h"
extern int func_020109a8(Context *),func_02010a98(Context *);
typedef Context Obj;
'''+s[:a]+u+v+control+s[b:]
    s=once(s,'extern struct { char pad[12]; int count; int pad10; Obj *objects; } gObject3dState;', '')
    s=s.replace('gObject3dState.count','gObject3dState.f_c').replace('gObject3dState.objects','((Context *)gObject3dState.f14)')
    s=s.replace('o->parent','((Context *)o->f27c)').replace('o->disabled','o->active').replace(')->disabled',')->active')
    for field,t,slot in [('animdata','AnimData','88'),('animentries','AnimEntry','8c'),
            ('tiledata','TileData','90'),('tileentries','TileEntry','94'),
            ('trackdataA','TrackDataA','98'),('trackentriesA','TrackEntry','a0'),
            ('trackdataB','TrackDataB','a4'),('trackentriesB','TrackEntry','a8')]:
        s=s.replace('o->'+field,'(('+t+' *)o->f'+slot+')')
    s=s.replace('o->simple &&','o->f80 &&').replace('*o->simple;','*(int *)o->f80;')
    s=s.replace('int pad8,padc; unsigned short *lengths;', 'void *pad8,*padc; unsigned short *lengths;')
    s=s.replace('int pad8; unsigned short *lengths;', 'void *pad8; unsigned short *lengths;')
    s=s.replace('char pad[8]; unsigned short *lengths;', 'int pad; void *values; unsigned short *lengths;')
    s=s.replace("signed int on:1","unsigned int on:1").replace("loop:1,value:16,done:1","loop:1; signed int value:16; unsigned done:1")
    (out/'object-update.c').write_text(s)
