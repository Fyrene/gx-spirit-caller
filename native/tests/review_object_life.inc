#include "duel_video.h"
#include "object_update.h"

extern struct M43 gScriptCameraMatrix;
static int release_calls;
static Context *release_arg;
static int note_release(Context *c){
    release_calls++;
    release_arg=c;
    return 1;
}
static int pool_life(void) {
    const int counts[]={1,8,32,112};
    const Context empty={0};
    unsigned char zero[sizeof(Context)]={0};
    int used=duel_live_bytes(0);
    for(unsigned k=0;k<4;k++){
        int n=counts[k];
        gObject3dState=(PcObject3dState){.first=8,.field=9,.limit=11,.ambient=17,.reserved=13,.flags=19};
        memset(&gScriptCameraMatrix,55,sizeof gScriptCameraMatrix);
        memset(&gObject3dFade,32,sizeof gObject3dFade);
        Object3d_Init(n);
        Context *p=gObject3dState.objects;
        CHECK(p && gObject3dState.count==n && gObject3dState.limit==64);
        CHECK(!gObject3dState.first && !gObject3dState.field && !gObject3dState.reserved);
        CHECK(!gObject3dState.flags && gObject3dState.ambient==17);
        CHECK(!memcmp(&gScriptCameraMatrix,zero,48) && !memcmp(&gObject3dFade,zero,16));
        CHECK(duel_block_length(p)>=n*sizeof *p && !((uintptr_t)p%_Alignof(Context)));
        for(int i=0;i<n;i++) CHECK(!memcmp(p+i,zero,sizeof *p));
        for(unsigned j=0;j<16;j++){
            Context *q=p+n-1;
            *q=empty;
            q->flags=0x1au|(j<<21);
            q->release=note_release;
            q->self=p;
            release_calls=0;
            release_arg=NULL;
            Object3d_ProcessRemoval(q);
            unsigned after=(j+1)&15;
            if(after>2){
                CHECK(release_calls==1 && release_arg==p && !memcmp(q,zero,sizeof *q));
            }else CHECK(!release_calls && q->flags==(0x1au|(after<<21)));
        }
        Context *last=p+n-1;
        last->reset=1;
        last->active=1;
        last->release=note_release;
        last->self=last;
        release_calls=0;
        for(int tick=1;tick<=3;tick++){
            Object3d_Update();
            CHECK(release_calls==(tick==3) && last->releaseCount==(tick%3));
        }
        CHECK(release_arg==last && !memcmp(last,zero,sizeof *last));
        Object3d_Finish();
        Object3d_Finish();
        CHECK(!gObject3dState.objects && gObject3dState.count==n && duel_live_bytes(0)==used);
    }
    return 0;
}
static int fades(void){
    for(int a=-16;a<=16;a++) for(int b=-16;b<=16;b++) for(int d=0;d<=32;d++){
        gObject3dFade=(FadeState){1,a,a,b,d,0};
        unsigned short regs[]={0,0x7654,0};
        memcpy(host_io+0x50,regs,sizeof regs);
        for(int i=1;i<=d+2;i++){
            int t=i<d?i:(d?d:1);
            int v=b;
            if(i<d){
                volatile float ratio=(float)i/d;
                volatile float product=ratio*(b-a);
                v=a+(int)product;
            }
            Object3d_UpdateFade();
            regs[0]=v<0?0xc3:0x83;
            regs[2]=v<0?-v:v;
            CHECK(!memcmp(host_io+0x50,regs,6));
            CHECK(gObject3dFade.value==v && gObject3dFade.elapsed==t &&
                  gObject3dFade.active==(i<d));
        }
    }
    puts("4 object pools, 64 release counts, 35937 signed fade schedules");
    return 0;
}

static int playback(void){
    int frames=3;
    unsigned short ticks[]={1,1,1}, keys[]={0,1,2};
    Cell cell={.width=3,.height=1};
    Cell *cells[13];
    for(int j=0;j<13;j++) cells[j]=&cell;
    TileGroup tile={.count=13,.cells=cells};
    TileGroup *tiles[]={&tile,&tile};
    TileData td={2,tiles};
    Anim channel={.count=3,.lengths=ticks};
    Anim *channels[]={&channel,&channel,&channel,&channel,&channel};
    AnimGroup anim={.count=5,.anims=channels};
    AnimGroup *groups[]={&anim,&anim};
    AnimData ad={2,groups};
    TrackA ta={.count=3,.length=3,.lengths=keys};
    TrackB tb={.count=3,.length=3,.lengths=keys};
    TrackA *aa[]={&ta,&ta};
    TrackB *bb[]={&tb,&tb};
    TrackDataA da={2,aa};
    TrackDataB db={2,bb};
    Object3d_Init(3);
    Context *parent=gObject3dState.objects,*o=parent+2;
    TileEntry te[2];
    AnimEntry ae[2];
    TrackEntry a[2],b[2];
    *o=(Context){.simple=&frames,.parent=parent,.tiledata=&td,.tileentries=te,.animdata=&ad,
        .animentries=ae,.trackdataA=&da,.trackentriesA=a,.trackdataB=&db,.trackentriesB=b};
    for(int mode=1;mode<=4;mode++) for(int loop=0;loop<2;loop++)
    for(int disabled=0;disabled<4;disabled++){
        memset(te,0,sizeof te);
        memset(ae,0,sizeof ae);
        memset(a,0,sizeof a);
        memset(b,0,sizeof b);
        parent->active=disabled&1;
        o->active=disabled>>1;
        o->simpleflags=(struct SimpleFlags){0};
        int start=mode&1?0:2;
        for(int pass=0;pass<2;pass++){
            int cmd=pass?mode:6;
            CHECK(Object3d_SetNodeAnimationMode(o,cmd,start,loop) && Object3d_SetMatrixAnimationMode(o,cmd,start,loop));
            CHECK(Object3d_SetColourAnimationMode(o,cmd,start,loop) && Object3d_SetTextureFrameMode(o,cmd,start,loop));
            CHECK(Object3d_SetVisibilityFrameMode(o,cmd,start,loop));
        }
        /* Mode 6 sets a tick within frame zero for the five-channel
         * animation, not the frame number used by the other tracks. */
        for(int i=0;i<2;i++) for(int j=0;j<5;j++){
            CHECK(ae[i].values[j].tick==start && !ae[i].values[j].index);
            ae[i].values[j]=(AnimValue){.index=start};
        }
        for(int t=1;t<=3;t++){
            Object3d_Update();
            int advance=disabled?0:mode>2?1:t;
            int pos=advance==3?(loop?0:2):advance;
            if(!(mode&1)) pos=2-pos;
            CHECK(o->simpleflags.value==pos);
            for(int i=0;i<2;i++){
                for(int j=0;j<13;j++) CHECK(te[i].values[j].value==pos);
                for(int j=0;j<5;j++) CHECK(ae[i].values[j].index==pos);
                CHECK(a[i].pos.index==pos && b[i].pos.index==pos);
            }
        }
    }
    Object3d_Finish();
    puts("96 five-track ticks with direction, loop, parent and child gating");
    return 0;
}
