"""A single model prefix and callback layout for all host Object3d callers."""
import re
def generate(main,out,once):
    def source(fn):return (main/(fn+'.c')).read_text()
    def body(fn,signature):
        s=source(fn)
        return s[s.index(signature):]
    s=body('Object3d_FindFree','Obj_0200ed48 *Object3d_FindFree(')
    s=s.replace('Obj_0200ed48','Context').replace('gObject3dState.count','gObject3dState.f_c').replace('gObject3dState.objs','((Context *)gObject3dState.f14)').replace('0x284','sizeof(Context)')
    d=body('func_0200ade8','int func_0200ade8(')
    d=d.replace('Obj *p','Context *p')
    d=once(d,'func_0200ae70(p);','func_0200ae70(&p->model);')
    s+='\n'+d
    d=body('func_0200edb8','Obj *func_0200edb8(').replace('Obj *','Context *')
    d=d.replace('gObject3dState[2]','gObject3dState.f8').replace('gObject3dState[4]','gObject3dState.f10')
    d=d.replace('o->items','o->model.f18').replace('0x284','sizeof *o')
    s+=d.replace('o->callback2','o->release').replace('o->callback','o->draw')
    d=body('func_0200eea8','int func_0200eea8(')
    d=d.replace('int func_0200eea8(void *o)','Context *func_0200eea8(Result *o)').replace('0x284','sizeof(Context)').replace('0x34','sizeof(Result)')
    s+=d
    d=body('func_0200eef0','int func_0200eef0(')
    d=d.replace('int func_0200eef0','Context *func_0200eef0').replace('0x284','sizeof(Context)').replace('0x34','sizeof(Result)')
    d=once(d,'int *r = (int *)func_0200edb8(p);','Context *r = func_0200edb8(p);')
    s+=d.replace('r[0x98 / 4] = (int)src;', 'r->f98=src;').replace('r[0x9c / 4]', 'r->textureMode').replace('return (int)r;', 'return r;')
    d=body('func_0200ef60','int func_0200ef60(')
    d=d.replace('int func_0200ef60(void *o, int a2)','Context *func_0200ef60(Result *o, Context *a2)')
    d=once(d,'int *p = (int *)Object3d_FindFree();','Context *p = Object3d_FindFree();')
    d=d.replace('0x284','sizeof *p').replace('0x34','sizeof *o')
    for off in ('18','1c'):
        d=d.replace('p[0x'+off+' / 4]', 'p->model.f'+off)
    s+=once(d,'p[0x27c / 4]','p->f27c')
    d=body('func_0200efe0','int func_0200efe0(')
    d=once(d,'int func_0200efe0(void *arg0, void *arg1, int arg2,','Context *func_0200efe0(Result *arg0, Context *arg1, void *arg2,')
    d=d.replace('int r =','Context *r =').replace('void *p;', 'Context *p;')
    d=d.replace('*(int *)((char *)p + 0x98)','p->f98').replace('*(int *)((char *)p + 0x9c)','p->textureMode')
    s+=once(d,'return (int)p;', 'return p;')
    (out/'object-instance.c').write_text('''
#include "pc/script-model.h"
#include "duel-object-state.h"
#include <stdlib.h>
extern void Task_InvokeLocked(void *);
extern int func_0201083c(Context *),func_020109a8(Context *),func_02010a98(Context *);
extern void func_0200da18(Context *,int);
extern int func_0200ae70(void *),func_0200af08(void *),func_0200af24(void *),func_0200afc8(void *),
    func_0200b06c(void *),func_0200b0c8(void *),func_0200b124(void *),func_0200b140(void *),
    func_0200b15c(void *),func_0200b178(void *);
'''+s+'''
#include "../object_instance.inc"
''')
    material=source('func_0200cf88.sp1p2')
    typedefs=material[material.index('typedef struct {\n    char pad[0x40]'):material.index('typedef struct { char pad[0x18]; Texture')]
    s=material[:material.index('typedef struct { s8 format;')]+'''
#include "pc/script-model.h"
#include "duel-object-state.h"
#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include "object-constants.inc"
typedef Context Obj;
typedef Dst_0200b250 Texture;
typedef DestEntry_0200b2f4 Palette;
typedef Context Resource;
extern unsigned char host_io[8192];
'''+typedefs
    ce=source('func_0200ce5c')
    ce=ce[ce.index('typedef enum'):]
    for a,b in [('Src *','Texture *'),('Aux *','Entry *'),('s->f1c','s->w1c'),('s->w4','s->h4'),('s->w6','s->h6'),('s->b0','s->a'),('obj->flag','obj->material.b10'),('t->a','t->b49'),('t->b','t->b4a')]:
        if a=='t->b':ce=ce.replace('t->b)','t->b4a)').replace('t->b,','t->b4a,')
        else:ce=ce.replace(a,b)
    s+=ce.replace('mode << 30','(u32)mode << 30')+body('func_0200cf64','void func_0200cf64(')
    d=material[material.index('extern const short gSinCosTable'):].replace('extern const int data_020b4a08;','')
    for i in range(4):d=d.replace(f'gObject3dState[{i}]',f'gObject3dState.f{i*2}')
    for name,t,field in [('entries','Entry','model.f00'),('matrixTracks','MatrixTracks','f88'),('colorTracks','ColorTracks','f90'),
        ('textureTracks','FrameTracks','f98'),('matrixTimes','MatrixTime','f8c'),('colorTimes','ColorTime','f94'),
        ('textureTimes','FrameTime','fa0'),('resource','Context','f27c'),('overrides','void *','f280')]:
        d=d.replace('o->'+name,f'(({t} *)o->{field})')
    for obj in ('o','resource'):
        d=d.replace(obj+'->textures',f'((Texture *){obj}->model.f18)').replace(obj+'->palettes',f'((Palette *){obj}->model.f1c)')
    d=d.replace('o->flags.','o->material.').replace('o->textureCache','o->entries').replace('o->paletteCache','o->entries2')
    d=d.replace('tex->width','tex->h4').replace('tex->height','tex->h6').replace('texture->format','texture->a')
    d=d.replace('texture->address','texture->w18').replace('pal->address','pal->f8').replace('[ti].address','[ti].w18').replace('[pi].address','[pi].f8')
    d=d.replace('1 << idx','1u << idx')
    s+=d.replace('int format;', 'int format=0;')
    draw=source('func_0200da18')
    s+=draw[draw.index('struct M'):draw.index('typedef struct Obj')]
    d=draw[draw.index('void func_0200da18('):]
    d=d.replace('gObject3dState[2]','gObject3dState.f4').replace('obj->callback','obj->draw')
    for name,t,field in [('nodes','Node','model.f08'),('indices','signed char','model.f14'),('lists','List','model.f04'),
        ('anim','Anim','fa4'),('states','State','fa8'),('matrices','char','model.f10'),('transforms','struct M *','f280')]:
        d=d.replace('obj->'+name,f'(({t} *)obj->{field})')
    d=d.replace('obj->flag60','(obj->flags&16)').replace('obj->mask','obj->a').replace('obj->flag7c','(obj->flags2&(1u<<30))')
    d=d.replace('1<<idx','1u<<idx')
    s+='''
_Static_assert(sizeof(Node)==104 && sizeof(Entry)==88 && sizeof(List)==sizeof(E8),"model strides");
extern unsigned gGxDmaChannel;
extern void MI_SendGXCommand(unsigned,const void *,unsigned);
extern void func_0208ea74(const void *);
'''+d
    s=re.sub(r'\*\(volatile (?:u32|unsigned int) \*\)0x04000([0-9a-f]{3})',r'*(volatile u32 *)(host_io+0x\1)',s)
    if '0x04000' in s:raise ValueError('material MMIO')
    (out/'object-draw.c').write_text(s)
