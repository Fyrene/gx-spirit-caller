"""Adapt all original YIMD import helpers as a unit. File records remain
packed, only decoded pointers and native strides change."""
def generate(main,out,once):
    def src(n):
        return (main/f'func_0200{n}.c').read_text()
    u=src('b384')
    s=u[:u.index('extern void *Task_PostLocked')]
    s=once(s,'int v, hi;', 'const char *v; int hi;')
    s=once(s,'int w8,wc,w10,w14,w18,w1c; } Dst_', 'const char *w8; int wc; const char *w10; int w14,w18,w1c; } Dst_')
    s=once(s,'int f0,f4,f8;', 'const char *f0; int f4,f8;')
    source=(main/'func_020265e4.c').read_text()
    flags=source[source.index('typedef struct {\n unsigned int b0:4'):source.index('typedef struct { char pad[0x34]')]
    (out/'script-model.h').write_text('#pragma once\n'+s+flags+"""
typedef struct Context {
    Result model;
    int x,y,z,rx,ry,rz,sx,sy,sz;
    void (*draw)(struct Context *,int);
    int (*release)(struct Context *);
    struct Context *self;
    union {unsigned flags; F60 f60; struct {unsigned on:1,active:1,live:1,reset:1,mid:17,releaseCount:4,refs:5,upper:2;};
        struct {unsigned a:5,noalpha:1,scalealpha:1,lights:1,depth:1,fog:1,b10:1,owncull:1,b12:1,
            c0:1,c1:1,c2:1,c3:1,lightmask:4,rest:9,cull:2;} material;};
    unsigned short colors[4];
    int a;
    union {struct {int b,c,d;}; struct {unsigned enabled,scale,hidden;};};
    union {unsigned flags2; F7c f7c; struct {unsigned unused28:28,armed:1,tail:3;}; struct {unsigned low:26,cached:1,cached2:1,high:4;};
        struct {unsigned alpha:5,id:6,rest:5,mode:5,b21:8,animate:1,b30:1,ownlights:1;} poly;};
    void *f80; struct SimpleFlags {unsigned on:1,b1:1,b2:1,b3:1,b4:1,loop:1; signed int value:16,rest84:10;} simpleflags; void *f88,*f8c,*f90,*f94,*f98; int textureMode; void *fa0,*fa4,*fa8;
    int padac[4];
    struct {Dst_0200b250 texture; union {int value,index;};} entries[8];
    union {
        struct {DestEntry_0200b2f4 palette; union {int value,index;};} entries2[8];
        struct {int prior[47]; unsigned addr; int index; unsigned addr2;};
    };
    int index2;
    union {struct {unsigned mask,mask2;};struct {int global8,global10;};};
    void *f274; int reserved278; void *f27c,*f280;
} Context;
""")
    s='''#include "script-model.h"
#include <stdint.h>
#include <string.h>
extern void *Task_PostLocked(int,int,int);
extern void Task_InvokeLocked(void *);
_Static_assert(sizeof(Source)==96 && sizeof(Src_0200b250)==32 &&
   sizeof(SrcEntry_0200b2f4)==8 && sizeof(Obj2)==64,"native YIMD layout");
'''
    for n in ('ae70','b194','b208','b228','b250','b2f4','b35c'):
        body=src(n)
        body=body[body.index('int func_0200'+n+'('):]
        if n in ('b194','b208','b228'):
            body=once(body,'int a, int b,','void *a, const void *b,')
        if n in ('b250','b2f4'):
            body=once(body,'int base,','const char *base,')
            body=body.replace('0x20);','sizeof *dst);').replace('0xc);','sizeof *dest);')
        s+=body+'\n'
    # The first word is a blob-relative offset. A native E8 has a different
    # stride so the bulk copy must expand both fields record by record.
    t=src('b1bc')
    t=t[t.index('int func_0200b1bc('):]
    t=once(t,'struct E8 *base, int a1, int addend','E8 *base, const int *a1, const char *addend')
    t=once(t,'    MIi_CpuCopyFast(a1, base, count * 8);','')
    t=once(t,'int v = addend;', 'const char *v = addend;')
    t=once(t,'v += base[i].v;', 'v += a1[i*2]; base[i].hi=a1[i*2+1];')
    s+=t
    u=u[u.index('Result *func_0200b384('):]
    for a,b in [('0x34,4,0','sizeof *d,_Alignof(Result),0'),('0,d,0x34','0,d,sizeof *d'),
                ('(s->f48*0x20),4','s->f48*sizeof(Dst_0200b250),8'),
                ('(s->f50*0xc),4','s->f50*sizeof(DestEntry_0200b2f4),8'),
                ('(s->f28*8),4','s->f28*sizeof(E8),8')]:
        u=once(u,a,b)
    u=u.replace('(int)d->','d->').replace('(int)s+', '(char *)s+').replace('(int)s,','(char *)s,')
    u=once(u,'d->f04,(char *)s+s->f2c','d->f04,(const int *)((char *)s+s->f2c)')
    u=once(u,'if (d) func_0200ae70((Obj2 *)d);','if (d) {func_0200ae70((Obj2 *)d); Task_InvokeLocked(d);}')
    (out/'script-model.c').write_text(s+u+'\n#include "../script_model.inc"\n')
