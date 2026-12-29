#include "object_draw.h"
#include "camera_ports.h"
#include "resources.h"
#include <stdio.h>
#include <string.h>
#define CHECK(x) do { if(!(x)){fprintf(stderr,"%d %s\n",__LINE__,#x);return 1;} } while(0)
extern unsigned char host_io[8192];
extern void reference_nodes(void *,int *,void *,int,int *,int *,int,int *,int *,int *,void *);
static int trees(void){
    int before=duel_live_bytes(0);
    ModelNode *nodes=Memory_AllocForGroup(5*sizeof *nodes,8,0);
    CHECK(nodes);
    int order[]={3,1,4,0,2};
    PoseTrack tracks[5]={0};
    int scale[80],angles[80],translation[80];
    for(int j=0;j<80;j++){
        scale[j]=4096+(j%5-2)*128;
        angles[j]=j*1361;
        translation[j]=j*131-4337;
    }
    for(int i=0;i<5;i++){
        nodes[i]=(ModelNode){.parent=i<2?2*i+1:-1,.child=i<2?2*i+2:-1,
            .pose={4096-i*40,4096+i*30,4096,i*5000,(i+1)*2012,i*3311,17*i,1024-i,-89}};
        for(int j=0;j<9;j++)
            tracks[i].channel[j]=(PoseChannel){1+(i+j)%3,2+j%3,12*i+4*(j%3)};
    }
    PoseData data={32,scale,angles,translation,5,tracks};
    Mtx a={{4096,0,0,0,4096,0,0,0,4096,71,111,-87}};
    Mtx b={{0,4096,0,4096,0,0,0,0,-4096}};
    Mtx expected[10],got[10];
    Context o={.model={.f08=nodes,.f0c=order,.f20=5}};
    int stale=0;
    for(int frame=-1;frame<32;frame++) for(int shift=-1;shift<=3;shift++){
        reference_nodes(nodes,order,expected,shift,a.m,b.m,frame,scale,angles,translation,tracks);
        o.model.f30=shift;
        o.f80=frame<0?NULL:&data;
        o.simpleflags.value=frame;
        void (*visit)(Context *,int,Mtx *,Mtx *)=frame<0?Object3d_TransformNodes:Object3d_TransformAnimatedNodes;
        o.model.f10=got;
        memset(got,0x55,sizeof got);
        visit(&o,0,&a,&b);
        CHECK(!memcmp(got,expected,sizeof got));
        o.model.f10=NULL;
        memset(host_io+0x44c,0x55,4);
        visit(&o,0,&a,&b);
        ViewSlot slots[32];
        camera_snapshot_slots(slots);
        for(int j=0;j<5;j++){
            CHECK(!memcmp(slots[j].position,expected[2*j].m,48));
            CHECK(!memcmp(slots[j].direction,expected[2*j+1].m,36));
        }
        unsigned slot;
        memcpy(&slot,host_io+0x44c,4);
        stale+=slot!=4;
    }
    Memory_FreeBlock(nodes);
    CHECK(duel_live_bytes(0)==before);
    printf("165 trees, 825 matrix pairs and slots, %d stale slot selectors\n",stale);
    return stale;
}
static int draws, cameras;
static void record_draw(Context *o,int idx){
    if(!idx && o==gObject3dState.objects) draws++;
}
static int record_camera(Camera *cam){
    cameras=10*cameras+(cam==Object3d_GetView(0)?1:2);
    return 1;
}
static int filters(void){
    Context parent={0},o={.parent=&parent,.draw=record_draw,.f80=&parent};
    Camera *first=Object3d_InitView(0,0), *second=Object3d_InitView(1,1);
    first->fb0=second->fb0=record_camera;
    gObject3dState=(PcObject3dState){.objects=&o,.count=1};
    int stale=0,visible=0;
    for(unsigned i=0;i<1024;i++){
        first->fa8=i&1;
        second->fa8=i&2;
        o.flags=(i>>2)&7;
        parent.active=(i>>5)&1;
        unsigned group=i>>6;
        o.flags2=group<<21;
        draws=cameras=0;
        gObject3dState.field=77;
        memset(host_io+0x454,0x55,4);
        Object3d_Draw();
        int expected=((i&60)==20 && group<2 && (i&(1u<<group)));
        CHECK(draws==expected && cameras==((int[]){0,1,2,12})[i&3]);
        CHECK(!gObject3dState.field);
        visible+=draws;
        if(i&3){
            CHECK(host_io[0x440]==2);
            for(int j=0;j<16;j++) CHECK(camera_texture()[j]==(j%5==0?4096:0));
            stale+=memcmp(host_io+0x454,(unsigned[]){0},4)!=0;
        }
    }
    printf("1024 camera masks, %d draws, %d stale identity commands\n",visible,stale);
    return stale;
}
int main(void){
    Context empty={0};
    Object3d_TransformNodes(&empty,0,NULL,NULL);
    Object3d_TransformAnimatedNodes(&empty,0,NULL,NULL);
    int a=trees(),b=filters();
    CHECK(!a && !b);
    return 0;
}
