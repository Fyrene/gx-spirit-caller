"""Bind the original hierarchy walkers to the shared x64 model and camera."""
import re

def generate(main,out,once):
    def source(name):return (main/(name+'.c')).read_text()
    def regs(s):
        return re.sub(r'0x04000(440|44c|454)',r'(host_io+0x\1)',s)
    scene=source('Object3d_Draw')
    types=scene[:scene.index('typedef struct Obj')]
    s=scene[scene.index('extern struct M43'):]
    s=once(s,'extern void *func_02011098(int i);','')
    s=once(s,'extern void func_02011178(Mtx *src, Mtx *dst);','')
    for a,b in [('Obj *','Context *'),('gObject3dState.field','gObject3dState.f2'),
                ('gObject3dState.count','gObject3dState.f_c'),
                ('gObject3dState.objects','((Context *)gObject3dState.f14)'),
                ('cam->enabled','cam->fa8'),('cam->callback','cam->fb0'),
                ('&cam->a','cam->_blk00'),('&cam->b','cam->_blk30'),
                ('o->group','o->f7c.mode'),('o->parent->hidden','((Context *)o->f27c)->active'),
                ('o->parent','o->f27c'),('o->active','o->live'),('o->hidden','o->active'),
                ('o->enabled','o->on'),('o->special','o->f7c.b25'),('o->order','o->material.b12'),
                ('o->flag','o->simpleflags.on'),('o->model','o->f80'),('o->callback','o->draw')]:
        s=s.replace(a,b)
    for axis in 'xyz':s=s.replace('o->t'+axis,'o->'+axis)
    # DS callback at b0 is fb0, shifted to b8 after widening fac.
    with (out/'duel-camera.c').open('a') as f:
        f.write('''
#include "duel-object-state.h"
#include "pc/script-model.h"
extern unsigned char host_io[8192];
'''+types+regs(s))
    src=source('func_0200cb50')
    shared=src[src.index('typedef struct { int m'):src.index('typedef struct {\n char pad[8]')]
    anim=src[src.index('typedef struct { char p[0x48]'):src.index('typedef struct { char p[0xd4]')]
    decl=src[src.index('extern void func_02011178'):src.index('void func_0200cb50(')]
    tracks=source('func_0200bd90')
    tracks=tracks[:tracks.index('typedef struct Object')]+tracks[tracks.index('typedef struct Output'):]
    tracks=tracks.replace('Object *obj','Context *obj').replace('obj->data','obj->f80')
    tracks=once(tracks,'track = &data->tracks[index];','''track = &data->tracks[index];
    if(!track->b0 || !track->b1 || !track->b2 || !track->b3 || !track->b4 ||
       !track->b5 || !track->b6 || !track->b7 || !track->b8 || frame<0) abort();''')
    code='''
#include <nitro/g3.h>
#include <stddef.h>
#include <stdlib.h>
#include "pc/script-model.h"
extern unsigned char host_io[8192];
extern size_t duel_block_length(const void *);
'''+shared+anim+decl+tracks+'''
/* Four 0x1800-byte EUR ranges from 02186bc8 through 0218cbc8.
 * gObject3dState+0xd4 is the tx word of the animation result. */
Mtx data_021883c8[128],data_02186bc8[128],data_0218b3c8[128],data_02189bc8[128];
Mtx data_02186b30;
Anim data_02186b60;
_Static_assert(sizeof(Node)==104 && sizeof(Mtx)==48 && sizeof(Anim)==sizeof(Output) &&
    offsetof(Anim,tx)==0x5c && offsetof(Output,d)==0x5c,"node and track layout");
'''
    for n in ('c874','cb50'):
        t=source('func_0200'+n)
        t=t[t.index('void func_0200'+n+'('):]
        t=once(t,' if (!obj) return;', ''' if (!obj) return;
 if((unsigned)idx>=128 || (unsigned)idx>=duel_block_length(obj->model.f08)/sizeof(Node)) abort();''')
        for a,b in [('Obj *obj','Context *obj'),('obj->nodes','obj->model.f08'),
                    ('obj->matrices','((Mtx *)obj->model.f10)'),('obj->count','obj->model.f20'),
                    ('obj->indices','((int *)obj->model.f0c)'),('obj->shift','obj->model.f30'),
                    ('(obj->f84<<10)>>16,an','obj->simpleflags.value,(Output *)an'),
                    ('gObject3dState.f','an->tx')]:
            t=t.replace(a,b)
        code+=regs(t)
    shift=source('func_02011100')
    shift=once(shift,'if (shift <= 0) return;', 'if (shift <= 0) return; if(shift>=32) abort();')
    code+=re.sub(r'(p\[\d\]) <<= shift;',r'\1 = (int)((unsigned)\1 << shift);',shift)
    (out/'object-nodes.c').write_text(code)
