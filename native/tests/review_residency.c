/* Exercise the native texture lists through their providers, without mirroring
 * the private linked-list layout or treating host addresses as 32-bit keys. */
#include "texture_queue.h"
#include "card_pool.h"
#include <stdio.h>
#include <string.h>
#define CHECK(x) do { if (!(x)) { fprintf(stderr,"%d %s\n",__LINE__,#x); return 1; } } while (0)
typedef struct Node Node;
typedef Dst_0200b250 Tex;
typedef DestEntry_0200b2f4 Pal;
extern Node *func_0200fb18(Tex *),*func_0200fbd4(Tex *);
extern Node *func_0200fd1c(Pal *),*func_0200fd84(Pal *);
extern int func_0200fdfc(void *,Node *,int,int,int);
extern int func_02010040(void *,Node *,int);
extern unsigned func_020101b4(Tex *),func_02010354(Pal *);
extern unsigned char host_vram[],host_tex_palette[];
static char bytes[65][32];
static int pool(int type,unsigned base) {
    Tex tex[65];
    Pal pal[65];
    int palette=type==0;
    Node *nodes[64];
    CHECK(TextureVram_Init(3,16,0x18000,0,0x3000));
    for (unsigned i=0;i<65;i++) {
        tex[i]=(Tex){.a=type,.w8=bytes[i],.wc=32,.w18=base+i*32};
        pal[i]=(Pal){.f0=bytes[i],.f4=32,.f8=base+i*32};
    }
    for (unsigned j=0;j<64;j++) {
        unsigned i=(j*37)%64;
        void *q=palette?(void *)&pal[i]:(void *)&tex[i];
        CHECK(func_0200fdfc(q,NULL,palette,0,i%2));
        nodes[i]=palette?func_0200fd84(q):func_0200fbd4(q);
        CHECK(nodes[i]);
        CHECK((palette?func_0200fd1c(q):func_0200fb18(q))==(i%2?NULL:nodes[i]));
        for (unsigned k=0;k<j;k++) CHECK(nodes[i]!=nodes[(k*37)%64]);
    }
    CHECK(!func_0200fdfc(palette?(void *)&pal[64]:(void *)&tex[64],NULL,palette,0,0));
    for (unsigned i=0;i<64;i++) {
        void *q=palette?(void *)&pal[i]:(void *)&tex[i];
        unsigned *addr=palette?&pal[i].f8:&tex[i].w18;
        *addr=0xdead;
        CHECK(func_0200fdfc(q,nodes[i],palette,0,0) && *addr==base+i*32);
        CHECK(func_02010040(q,nodes[i],palette));
        CHECK((palette?func_0200fd84(q):func_0200fbd4(q))==nodes[i]);
        CHECK(func_02010040(q,nodes[i],palette));
        CHECK(!(palette?func_0200fd84(q):func_0200fbd4(q)));
        CHECK((palette?func_02010354(q):func_020101b4(q))==base+i*32);
        CHECK(func_0200fdfc(q,NULL,palette,1,0));
        CHECK((palette?func_0200fd84(q):func_0200fbd4(q))==nodes[i]);
        CHECK(func_02010040(q,nodes[i],palette));
        CHECK((palette?func_0200fd84(q):func_0200fbd4(q))==nodes[i]);
    }
    return 0;
}
static int moves(int type) {
    unsigned src=type==5?0:0x18000;
    CHECK(TextureVram_Init(3,16,0x18000,0,0x3000));
    memset(bytes[1],0x57,32);
    memset(bytes[2],0x76,32);
    memset(bytes[3],0x9a,32);
    Tex tex[2]={{0},{.a=type,.w8=bytes[1],.wc=32,.w18=src,.w10=bytes[2],.w14=16}};
    Pal pal[2]={{0},{.f0=bytes[3],.f4=32,.f8=0x3000}};
    CHECK(func_0200fdfc(tex+1,NULL,0,0,0) && func_0200fdfc(pal+1,NULL,1,0,0));
    Context objects[5]={0};
    gObject3dState.objects=objects;
    gObject3dState.count=5;
    Context *t=objects+4;
    *t=(Context){.on=1,.live=1,.cached=1,.cached2=1,.index=1,.index2=1,.addr=src+64,.addr2=0x3040,
                 .model={.f18=tex,.f1c=pal}};
    for (int i=0;i<4;i++) objects[i]=*t;
    objects[0].parent=t;
    objects[1].active=1;
    objects[2].on=0;
    objects[3].live=0;
    memset(host_vram+src+64,0,32);
    memset(host_vram+0x20020,0,16);
    CHECK(func_0200c0e4() && !func_0200c0e4() && !t->cached && t->cached2);
    CHECK(tex[1].w18==src+64 && !memcmp(host_vram+src+64,bytes[1],32));
    if (type==5) CHECK(!memcmp(host_vram+0x20020,bytes[2],16));
    CHECK(func_020101b4(tex+1)==src);
    memset(host_tex_palette+0x3040,0,32);
    CHECK(func_0200c2f8() && !func_0200c2f8() && !t->cached2);
    CHECK(pal[1].f8==0x3040 && !memcmp(host_tex_palette+0x3040,bytes[3],32));
    CHECK(func_02010354(pal+1)==0x3000);
    for (int i=0;i<4;i++) CHECK(objects[i].cached && objects[i].cached2);
    gObject3dState=(PcObject3dState){0};
    return 0;
}
static int edges(void) {
    CHECK(TextureVram_Init(3,16,0x18000,0,0x3000));
    Tex normal={.a=3,.w8=bytes[0],.wc=0x8000,.w18=0x18000};
    CHECK(func_020101b4(&normal)==0x18000 && func_0200fdfc(&normal,NULL,0,0,0));
    /* Second range begins after compressed texture indices. */
    normal.wc=0x14000;
    CHECK(func_020101b4(&normal)==0x2c000);
    normal.wc++;
    CHECK(func_020101b4(&normal)==0x80000);
    Tex special={.a=5,.wc=0x18000};
    CHECK(!func_020101b4(&special));
    special.wc++;
    CHECK(func_020101b4(&special)==0x80000);
    Pal tiny={.f0=bytes[1],.f4=8,.f8=0x3000};
    CHECK(func_0200fdfc(&tiny,NULL,1,0,0));
    CHECK(func_02010354(&tiny)==0x3010);
    Pal next={.f0=bytes[2],.f4=24,.f8=0x3010};
    CHECK(func_0200fdfc(&next,NULL,1,0,0));
    CHECK(func_02010354(&tiny)==0x3030);
    tiny.f4=0xd000;
    CHECK(func_02010354(&tiny)==0x80000);
    return 0;
}
static int queue(void) {
    static char data[0x80000];
    CHECK(TextureVram_Init(3,16,0x18000,0,0x3000));
    Context guard={.refs=30};
    Tex item={.a=3,.w8=data,.wc=0x4004};
    CHECK(!func_02010408(&item,&guard,0,0));
    item.wc=0x80001;
    CHECK(!func_02010408(&item,&guard,0,1));
    CHECK(!pc_pending_uploads() && guard.refs==30 && !guard.active);
    for (int special=0;special<=1;special++) for (int n=1;n<=32;n++) {
        Tex q={.a=special?5:3,.w8=data,.wc=(unsigned)(n*0x4000-4),.w10=data,.w14=16};
        Context ctx={0};
        unsigned chunks=n+special;
        CHECK(func_02010408(&q,&ctx,0,0)==(chunks<=31));
        if (chunks>31) { CHECK(!pc_pending_uploads() && !ctx.active && !ctx.refs); continue; }
        CHECK(ctx.active && ctx.refs==chunks && pc_pending_uploads()==chunks);
        CHECK(func_02010a98(&ctx));
        while (chunks) {
            CHECK(func_02010b08());
            chunks--;
            CHECK(pc_pending_uploads()==chunks);
        }
    }
    Context owner={0};
    Pal p={.f0=data,.f4=32};
    for (int i=0;i<255;i++) CHECK(func_02010408(&p,&owner,1,1));
    CHECK(!func_02010408(&p,&owner,1,1) && !owner.refs && !owner.active && pc_pending_uploads()==255);
    CHECK(func_02010a98(&owner));
    for (int i=0;i<255;i++) CHECK(func_02010b08());
    CHECK(!pc_pending_uploads());
    return 0;
}
int main(void) {
    CHECK(!pool(0,0x3000) && !pool(3,0x18000) && !pool(5,0));
    CHECK(!edges() && !moves(3) && !moves(5) && !queue());
    puts("3 x 64 nodes, locked and skipped, texture and palette moves, split and wrapped queues OK");
    return 0;
}
