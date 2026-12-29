#include "model_instance.h"
#include "object_draw.h"
#include "card_pool.h"
#include "resources.h"
#include <stdio.h>
#include <string.h>
#define CHECK(x) do { if (!(x)) { fprintf(stderr,"materials:%d %s\n",__LINE__,#x); return 1; } } while (0)
static int slots(void) {
    Context pool[32], expected[32];
    PcObject3dState old=gObject3dState;
    gObject3dState.objects=pool;
    gObject3dState.count=0;
    CHECK(!Object3d_FindFree());
    gObject3dState.count=32;
    for (int i=0;i<=32;i++) {
        memset(pool,0x55,sizeof pool);
        if (i<32) pool[i].on=0;
        memcpy(expected,pool,sizeof pool);
        if (i<32) memset(expected+i,0,sizeof *pool);
        CHECK(Object3d_FindFree()==(i<32 ? pool+i : NULL));
        CHECK(!memcmp(pool,expected,sizeof pool));
    }
    gObject3dState=old;
    return 0;
}
static int masks(void) {
    int (*const change[])(Context *,int,int)={Object3d_SetNodeVisibilityMask,Object3d_SetMaterialEnableMask,Object3d_SetAlphaScaleMask,Object3d_SetZeroAlphaMask};
    Context obj={0}, expected;
    unsigned *fields[]={&expected.enabled,&expected.scale,&expected.hidden};
    for (int i=0;i<4;i++) for (int bit=-2;bit<32;bit++) for (int set=0;set<=1;set++) {
        obj.a=0x1234; obj.enabled=0x34567890; obj.scale=0x87654321; obj.hidden=0xff0000ff;
        unsigned v=i==0 ? (unsigned)obj.a : i==1 ? obj.enabled : i==2 ? obj.scale : obj.hidden;
        unsigned bits=bit<0 ? ~0u : (1u<<bit);
        v=set ? v|bits : v&~bits;
        memcpy(&expected,&obj,sizeof obj);
        if (!i) memcpy(&expected.a,&v,4);
        else *fields[i-1]=v;
        CHECK(change[i](&obj,bit,set) && !memcmp(&obj,&expected,sizeof obj));
    }
    return 0;
}
static int lights(void) {
    Context obj={0};
    unsigned char bytes[32*0x58];
    CHECK(sizeof(ModelMaterial)==0x58 && offsetof(ModelMaterial,light0)==0x40);
    obj.model.f00=Memory_AllocForGroup(sizeof bytes,4,0);
    CHECK(obj.model.f00);
    memset(bytes,0x55,sizeof bytes);
    memcpy(obj.model.f00,bytes,sizeof bytes);
    for (int i=0;i<32;i++) for (int flags=0;flags<16;flags++) {
        obj.flags2=0x6543210;
        for (int j=0;j<4;j++) bytes[i*0x58+0x40+j]=(flags>>j)&1;
        CHECK(Object3d_SetMaterialLights(&obj,i,flags|0xff00));
        CHECK(obj.flags2==0x86543210 && !memcmp(bytes,obj.model.f00,sizeof bytes));
        CHECK(Object3d_SetMaterialLights(&obj,-1,15) && obj.flags2==0x6543210);
        CHECK(!memcmp(bytes,obj.model.f00,sizeof bytes));
    }
    CHECK(!Object3d_SetMaterialLights(&obj,32,1));
    Memory_FreeBlock(obj.model.f00);
    obj.model.f00=NULL;
    unsigned matrix[32][12]={0};
    const unsigned *expected[32]={0};
    CHECK(!Object3d_SetTextureMatrixOverride(&obj,-1,NULL) && !Object3d_SetTextureMatrixOverride(&obj,32,NULL) && !obj.f280);
    for (int i=31;i>=0;i--) {
        matrix[i][11]=i+100;
        expected[i]=matrix[i];
        CHECK(Object3d_SetTextureMatrixOverride(&obj,i,matrix[i]));
        CHECK(duel_block_length(obj.f280)==sizeof expected);
        CHECK(!memcmp(expected,obj.f280,sizeof expected));
    }
    CHECK(Object3d_SetTextureMatrixOverride(&obj,1,NULL) && !obj.f280[1]);
    CHECK(obj.f280[31][11]==131 && obj.f280[0][11]==100);
    CHECK(Object3d_FreeResources(&obj));
    return 0;
}
static int palette(void) {
    static unsigned short pixels[65536], adjacent[2]={17,99};
    for (unsigned i=0;i<65536;i++) pixels[i]=i;
    DestEntry_0200b2f4 entries[3]={{(char *)adjacent,4,0},{(char *)pixels,sizeof pixels,0},
                                    {(char *)adjacent,4,0}};
    Context obj={0};
    obj.model.f1c=entries;
    obj.model.f28=3;
    obj.flags2=0x81234567;
    obj.parent=&obj;
    CHECK(!Object3d_AdjustPaletteBrightness(&obj,1,16) && !obj.f274);
    obj.parent=NULL;
    for (int a=-16;a<=16;a++) {
        CHECK(Object3d_AdjustPaletteBrightness(&obj,1,a));
        CHECK(obj.flags2==0x91234567 && obj.reserved278==1 && obj.f274);
        CHECK(!Object3d_AdjustPaletteBrightness(&obj,2,a));
        for (unsigned i=0;i<65536;i++) {
            unsigned result=0;
            for (int shift=0;shift<15;shift+=5) {
                unsigned c=(i>>shift)&31;
                unsigned v=a>0 ? (c*(16-a)+31*a)/16 : c*(16+a)/16;
                result|=v<<shift;
            }
            CHECK(pixels[i]==(a ? result : i));
        }
    }
    CHECK(Object3d_AdjustPaletteBrightness(&obj,1,0));
    for (unsigned i=0;i<65536;i++) CHECK(pixels[i]==i);
    for (int i=0;i<2;i++) CHECK(Object3d_DiscardPaletteBackup(&obj) && !obj.f274 &&
        !obj.reserved278 && obj.flags2==0x81234567);
    CHECK(adjacent[0]==17 && adjacent[1]==99);
    return 0;
}
static int constructors(void) {
    PcObject3dState old=gObject3dState;
    Context pool[3]={0}, parent={0};
    gObject3dState=(PcObject3dState){.objects=pool,.count=3,.flags=0x345678,.reserved=0x785634};
    parent.archive=Memory_AllocForGroup(17,4,0);
    memset(parent.archive,0x6a,17);
    int baseline=duel_live_bytes(0);
    CHECK(!Object3d_FreeResources(NULL));
    CHECK(!Object3d_Create(NULL) && !Object3d_CreateWithAnimation(NULL,NULL,1));
    CHECK(!Object3d_CreateChild(NULL,&parent) && !Object3d_CreateAnimatedChild(NULL,&parent,NULL,1));
    for (int kind=0;kind<4;kind++) for (int flag=0;flag<3;flag++)
    for (int present=0;present<2;present++) for (int free=0;free<4;free++) {
        memset(pool,0,sizeof pool);
        for (int i=0;i<free;i++) pool[i].on=1;
        int child=kind>=2;
        int success=free<3 && (kind!=1 || flag==1);
        int attach=success && (kind&1) && flag==1 && present;
        Result model={.f20=35,.f24=0,.f28=0,.f2c=39,.f30=45};
        void **fields[]={&model.f00,&model.f04,&model.f08,&model.f0c,&model.f10,&model.f14,
                         &model.f18,&model.f1c};
        for (int i=0;i<8;i++) *fields[i]=Memory_AllocForGroup(32+i,8,0);
        TrackDataA *track=NULL;
        if (present) {
            track=Memory_AllocForGroup(sizeof *track,8,0);
            track->count=1;
            track->tracks=Memory_AllocForGroup(sizeof(TrackA *),8,0);
            track->tracks[0]=Memory_AllocForGroup(sizeof(TrackA),8,0);
        }
        Context *p=kind==0 ? Object3d_Create(&model) :
            kind==1 ? Object3d_CreateWithAnimation(&model,track,flag) :
            kind==2 ? Object3d_CreateChild(&model,&parent) : Object3d_CreateAnimatedChild(&model,&parent,track,flag);
        if (!attach && track) CHECK(Object3d_FreeTextureTracks(track));
        if (!success) {
            CHECK(!p && Object3d_FreeModelArrays(&model));
        } else {
            CHECK(p==pool+free && p->self==p && p->draw==Object3d_DrawNode && p->release==Object3d_FreeResources);
            CHECK(p->parent==(child ? &parent : NULL));
            CHECK(p->global8==0x345678 && p->global10==0x785634);
            CHECK(p->flags==5 && p->flags2==0x20000000);
            CHECK(p->sx==4096 && p->sy==4096 && p->sz==4096);
            CHECK(p->a==-1 && p->b==-1 && p->c==-1 && !p->d);
            CHECK(p->textureMode==attach && p->trackdataA==(attach ? track : NULL));
            for (int i=0;i<8;i++) CHECK(p->entries[i].value==-1 && p->entries2[i].value==-1);
            if (child) model.f18=model.f1c=NULL;
            CHECK(!memcmp(&model,&p->model,offsetof(Result,f30)+4));
            p->pose_archive=Memory_AllocForGroup(63,4,0);
            p->texture_archive=Memory_AllocForGroup(57,4,0);
            p->archive=Memory_AllocForGroup(80,4,0);
            p->f274=Memory_AllocForGroup(42,4,0);
            CHECK(p->release(p));
        }
        CHECK(duel_live_bytes(0)==baseline && ((char *)parent.archive)[16]==0x6a);
    }
    Memory_FreeBlock(parent.archive);
    gObject3dState=old;
    return 0;
}
static unsigned calls;
static void count_packet(unsigned dma, const void *data, unsigned bytes) {
    (void)dma;
    (void)data;
    (void)bytes;
    calls++;
}
#include "review_model_lists.inc"
#include "review_object_life.inc"
#include "review_texture_ports.inc"
int main(void) {
    pc_bind_geometry(count_packet);
    MI_SendGXCommand(3, &calls, 0);
    pc_bind_geometry(NULL);
    CHECK(!calls);
    MI_SendGXCommand(3,NULL,0);
    CHECK(!texture_ports() && !fifo() && !model_lists());
    CHECK(!pool_life() && !fades() && !playback());
    int before=duel_live_bytes(0);
    CHECK(!slots() && !constructors() && !masks() && !lights() && !palette());
    CHECK(duel_live_bytes(0)==before);
    puts("96 constructors, 34 pool cases, 272 masks, 512 lights, 32 matrix slots, 2162688 fade colors OK");
    return 0;
}
