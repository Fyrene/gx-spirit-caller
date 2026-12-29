/* Compare every u16 input against EUR ARM9 data at 020bef80. */
#include "game/ov000_story.h"
#include "card.h"
#include "script_command.h"
extern int Script_InitShared(int),Script_GetSharedValue(int);
#include "rotation.h"
#include <stdio.h>
#include <string.h>
#define CHECK(x) do { if(!(x)){fprintf(stderr,"%d %s\n",__LINE__,#x);return 1;} } while(0)
extern void Object3d_MakeRotationX(int *,int),Object3d_MakeRotationY(int *,int),Object3d_MakeRotationZ(int *,int);
extern void SpriteList_MakeMatrix(int,int,int,int *);

#define Ov000_InitCamera reference_camera
#include "../../src/overlay000/Ov000_InitCamera.c"
#undef Ov000_InitCamera
/* Only entry 23 is read. Verify against the dump before using it. */
const short gSinCosTable_From192[24][2]={[23]={1327,3875}};

static int camera(void) {
    Camera instance,expected;
    for (int i=0;i<16;i++) {
        Camera *target=(i&8)?&instance:&gOv000_DefaultCamera;
        memset(target,0,sizeof *target);
        target->distance=87654;
        target->aspect=17;
        gOv000_Camera=(i&8)?target:NULL;
        reference_camera(i&3,(i>>2)&1);
        CHECK(gOv000_Camera==target);
        memcpy(&expected,target,sizeof expected);
        memset(target,0,sizeof *target);
        target->distance=87654;
        target->aspect=17;
        gOv000_Camera=(i&8)?target:NULL;
        Ov000_InitCamera(i&3,(i>>2)&1);
        CHECK(gOv000_Camera==target && !memcmp(&expected,target,sizeof expected));
    }
    gOv000_Camera=NULL;
    return 0;
}
static int scaled(int n,int scale) {
    long long inverse=((1LL<<44)/scale+0x80000)>>20;
    return (int)((inverse*n+2048)>>12);
}
int main(int argc,char **argv) {
    short table[4096][2];
    CHECK(argc==2 && card_open_eur(argv[1]));
    CHECK(card_main_data(0x020bef80,table,sizeof table));
    CHECK(!memcmp(table[215],gSinCosTable_From192[23],4));
    CHECK(!camera());
    PcScriptState state={0};
    CHECK(Script_InitShared(1));
    for (int v=-32768;v<=32767;v++) {
        unsigned idx=((unsigned)v&255)*16;
        int reg=((unsigned)v>>8)&31;
        for (int op=11;op<=12;op++) {
            int result=table[idx][op==11]>>4;
            CHECK(ScriptObject_Calculate(&state,op,reg,v)==1 && Script_GetSharedValue(reg)==result);
            CHECK(ScriptObject_Calculate(&state,op,32+reg,v)==1 && (int)state.values[reg]==result);
        }
    }
    puts("262144 script trig writes");
    void (*fn[])(int *,int)={Object3d_MakeRotationX,Object3d_MakeRotationY,Object3d_MakeRotationZ};
    for (int a=0;a<65536;a++) {
        int s=table[a/16][0],c=table[a/16][1];
        CHECK(pc_sine(a/16)==s && pc_cosine(a/16)==c);
        int ref[3][12]={{4096,0,0,0,c,s,0,-s,c},{c,0,-s,0,4096,0,s,0,c},{c,s,0,-s,c,0,0,0,4096}};
        for (int axis=0;axis<3;axis++) {
            int m[14];
            for (int i=0;i<14;i++) m[i]=0x12345678;
            fn[axis](m+1,a);
            CHECK(!memcmp(m+1,ref[axis],48) && m[0]==0x12345678 && m[13]==0x12345678);
        }
        const int scales[]={1,17,256,1024,2048,3072,4095,4096,4097,5120,6144,8192,9001,16384,32767,65536};
        int x=scales[a&15],y=scales[15-(a&15)];
        int want[]={scaled(c,x),scaled(s,x),-scaled(s,y),scaled(c,y)};
        int got[6]={1,2,3,4,5,6};
        SpriteList_MakeMatrix(x,y,a,got+1);
        CHECK(got[0]==1 && got[5]==6 && !memcmp(want,got+1,sizeof want));
    }
    puts("196608 object matrices, 65536 scale rotations, 16 camera initializations");
    return 0;
}
