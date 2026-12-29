#include "geometry_buffer.h"
extern unsigned char host_io[8192];
extern void G3d_LoadTextureMatrix(const unsigned *);
extern int gGxDmaChannel;

static int fifo(void){
    /* 118 words per physical DMA piece. The FIFO observes their concatenation. */
    unsigned data[237], copy[237];
    pc_geometry_begin();
    for(unsigned n=0;n<=237;n++){
        for(unsigned i=0;i<n;i++) data[i]=copy[i]=(n<<16)|i;
        MI_SendGXCommand(n&3,data,n*4);
        memset(data,0,sizeof data);
        G3_SwapBuffers(0,0);
        const PcGeometryFrame *f=pc_geometry_front();
        CHECK(f && f->count==!!n && f->length==n);
        if(n) CHECK(f->batches[0].dma==(n&3) && f->batches[0].length==n &&
                    !memcmp(f->words,copy,n*4));
    }
    pc_geometry_release();
    return 0;
}
static Context *expected_owner;
static unsigned children;
static void record_child(Context *o,int id) {
    children=children*10+(o==expected_owner?(unsigned)id:9);
}
static int model_lists(void){
    unsigned matrix[16],expected[16];
    for(unsigned i=0;i<16;i++){
        matrix[i]=0x893abc01u+i*0x1020304u;
        expected[i]=i<12?matrix[i]*16:matrix[i];
    }
    G3d_LoadTextureMatrix(matrix);
    CHECK(host_io[0x440]==3 && !memcmp(camera_texture(),expected,sizeof expected));
    Context o={0};
    Object3d_DrawNode(NULL,0);
    Object3d_DrawNode(&o,0);
    expected_owner=&o;
    ModelNode nodes[2]={0};
    nodes[1]=(ModelNode){.parent=2,.child=3,.count=1,.start=2};
    ModelMaterial materials[2]={0};
    materials[1]=(ModelMaterial){.alpha=31,.palette=-1,.texture=-1};
    materials[1].rgb[3]=9;
    signed char indices[]={0,0,1,1};
    unsigned words[]={0x30,0xdeadbbef,0x14,1,0x20,0x14};
    E8 lists[2]={{0},{(char *)words,sizeof words}};
    const unsigned *transforms[]={NULL,matrix};
    Mtx slots[4];
    for(int k=0;k<4;k++) for(int i=0;i<12;i++) slots[k].m[i]=100*k+i;
    o.model=(Result){.f00=materials,.f04=lists,.f08=nodes,.f14=indices,.f20=2};
    o.draw=record_child;
    unsigned char keys[]={0,1};
    TrackB track={.pad8=keys};
    TrackB *tracks[]={NULL,&track};
    TrackDataB timeline={.count=2,.tracks=tracks};
    TrackEntry entries[2]={0};
    o.trackentriesB=entries;
    pc_geometry_begin();
    unsigned emitted=0;
    for(unsigned mask=0;mask<1024;mask++){
        nodes[1].visible=mask&1;
        o.flags=mask&2?16:0;
        o.a=mask&4?2:1;
        o.trackdataB=mask&8?&timeline:NULL;
        track.pad=mask&16?2:0;
        entries[1].pos.index=!!(mask&32);
        o.enabled=mask&64?2:1;
        o.flags2=mask&128?1u<<30:0;
        o.f280=mask&256?transforms:NULL;
        o.model.f10=mask&512?slots:NULL;
        words[1]=0xdeadbbef;
        children=0;
        Object3d_DrawNode(&o,1);
        CHECK(children==23);
        G3_SwapBuffers(0,0);
        const PcGeometryFrame *f=pc_geometry_front();
        int visible=(mask&24)==24?!!(mask&32):mask&2?!!(mask&4):!!(mask&1);
        if(!visible || !(mask&64)){
            CHECK(!f->count && words[1]==0xdeadbbef);
            continue;
        }
        emitted++;
        CHECK(f->count==(mask&512?2u:1u) && f->length==(mask&512?4u:6u));
        CHECK(words[1]==(mask&128?0x0009bbefu:0xdeadbbefu));
        CHECK(!memcmp(f->words,words,8) && !memcmp(f->words+f->length-2,words+4,8));
        CHECK(f->batches[0].dma==(unsigned)gGxDmaChannel);
        if(mask&256) CHECK(f->batches[0].mode==2 && !memcmp(f->batches[0].uv,expected,sizeof expected));
        if(mask&512){
            CHECK(f->batches[1].mode==1 && f->batches[1].start==2);
            CHECK(!memcmp(f->batches[1].view,slots[2].m,48));
            CHECK(!memcmp(f->batches[1].vectors,slots[3].m,36));
        }else CHECK(!memcmp(f->words,words,sizeof words));
        unsigned color;
        memcpy(&color,host_io+0x480,4);
        CHECK(color==32767);
    }
    pc_geometry_release();
    CHECK(emitted==256);
    printf("238 FIFO sizes, 1024 node masks, %u emitted lists\n",emitted);
    return 0;
}
