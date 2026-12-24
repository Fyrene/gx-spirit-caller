"""Adapt the DS script-to-object bridge. Keep all flags over the same
two words as the material callback, including the 4-bit group at bit 21."""
import re

def generate(main,once):
    def body(n):
        s=(main/f'func_020{n}.c').read_text()
        return s[s.index(f'int func_020{n}('):]
    p=body('0c428')
    p=once(p,'State *s','Context *s').replace(' Entry *e;',' DestEntry_0200b2f4 *e;')
    p=once(p,'e = &s->entries[index];','''if ((unsigned)index >= (unsigned)s->model.f28) abort();
 e = (DestEntry_0200b2f4 *)s->model.f1c+index;
 if(s->f274 && duel_block_length(s->f274)<(unsigned)e->f4) abort();''')
    for src,dst in [('s->busy','s->f27c'),('s->backup','s->f274'),('s->index','s->reserved278'),
                    ('s->flags','s->flags2'),('e->data','((u16 *)e->f0)'),('e->size','e->f4')]:
        p=p.replace(src,dst)
    c=body('0c558').replace('state_0200c558_t','Context')
    for field in ('7c','274','278'):
        c=c.replace('p->f_'+field,'p->'+dict(zip(('7c','274','278'),('flags2','f274','reserved278')))[field])
    dma=body('0c594').replace('Obj_0200c594','Context').replace('Rec_0200c594','DestEntry_0200b2f4')
    for src,dst in [('gObject3dState.objs','gObject3dState.f14'),('gObject3dState.count','gObject3dState.f_c'),
                    ('o->off','o->active'),('o->need','o->live'),('o->f278','o->reserved278'),
                    ('&o->recs[o->reserved278]','(DestEntry_0200b2f4 *)o->model.f1c+o->reserved278'),
                    ('r->w0','r->f0'),('r->w1','r->f4'),('r->w2','r->f8')]:
        dma=dma.replace(src,dst)
    ready=body('25880').replace('Obj02025880','Obj').replace('field16a.bit','flags.b')
    ready=ready.replace('field_a4','target').replace('field60.bit1','active')
    pose=body('265e4')
    for src,dst in [('Obj02025880','Obj'),('o->p;', 'o->target;'),('o->p->','o->target->'),
                    ('o->p,','o->target,'),('Dest *p','Context *p'),('p->pos.','p->'),
                    ('o->target->scale.','o->target->s'),('o->delta','o->v4'),
                    ('o->mode','o->h162'),('o->id','o->h164'),('o->index','(short)o->h166'),
                    ('o->old','o->h160'),('o->stamp','o->w15c'),('void *stamp','unsigned stamp'),
                    ('o->alpha','o->v3.x'),('o->e8','o->v5.x'),('o->flags.hi','(o->bits>>12)'),
                    ('Global *g','Pool *g'),('g->base','g->pairs[1].a'),('g->limit','g->pairs[1].b'),
                    ('g->fixed','g->pairs[2].a'),('->h64','->colors[0]'),('(LookupObj *)','')]:
        pose=pose.replace(src,dst)
    for axis in 'xyz':
        pose=once(pose,'o->r'+axis+'<<4','(unsigned)o->rot.'+axis+'<<4')
    draw=body('25678').replace('Obj02025880','Obj').replace('(LookupObj *)','')
    draw=once(draw,'*(volatile int *)0x04000440','*(volatile int *)(host_io+0x440)')
    for prefix,member in [('d','v4'),('s','scale'),('','pos')]:
        for axis in 'xyz':
            var='o->'+member+'.'+axis
            original='o->'+prefix+axis
            draw=once(draw,original+' <<= 4;',var+' = (int)((unsigned)'+var+' << 4);')
            draw=once(draw,original+' >>= 4;',var+' >>= 4;')
    draw=draw.replace('o->d0','o->v3.x').replace('o->index','(short)o->h166')
    draw=once(draw,'if (draw) func_02025a80(o);','if (draw) { fputs("Unbound textured sprite submission",stderr); abort(); }')
    return '''
#include <nitro/gx_load.h>
typedef unsigned short u16;
extern unsigned char host_io[8192];
extern unsigned Script_GetFrame(void);
extern void DC_FlushRange(const void *,unsigned);
'''+p+c+dma+ready+pose+draw
