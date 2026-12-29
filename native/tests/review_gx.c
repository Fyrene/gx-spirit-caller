#include "camera_ports.h"
#include <nitro/fx_mtx.h>
#include <stdio.h>
#include <string.h>
#include <limits.h>
#define CHECK(x) do { if (!(x)) { fprintf(stderr,"GX:%d %s\n",__LINE__,#x); return 1; } } while (0)
extern unsigned char host_io[8192];
extern unsigned gG3dGlobal[153];
extern void NNS_G3dInit(void), G3X_Init(void), G3X_InitTable(void);
extern void G3X_SetClearColor(int,int,short,int,int), G3X_SetFog(int,int,int,short);
extern void G3d_ResetMatrixStacks(void), G3d_ResetDrawingState(void), G3X_InitMtxStack(void);
extern void G3_LoadMtx43(const void *), Matrix_TransposeBasis(int *,int *);
extern void MTX_Rot22_(struct Mtx22 *,int,int), MTX_SetScale22_(struct Mtx22 *,int,int);
extern const unsigned *pc_shininess_table(void);

/* Compile the original initializer with distinct DS-addressed matrix owners. */
struct Mtx33 {int m[9];};
struct Mtx43 {int m[12];};
struct Mtx44 {int m[16];};
static unsigned expected[153];
static struct Mtx33 gG3dGlobal_ModelRotation;
static struct Mtx43 gNNS_G3dGlb_CameraMtx;
static struct Mtx44 gG3dGlobal_ProjectionMatrix;
#define gG3dGlobal expected
#define MTX_Identity33_ ref33
#define MTX_Identity43_ ref43
#define MTX_Identity44_ ref44
#define NNS_G3dGlbInit ref_global
#include "../../src/main/NNS_G3dGlbInit.legacy_sp3.c"
#undef gG3dGlobal
static const int i43[12]={[0]=4096,[4]=4096,[8]=4096};
static const int i44[16]={[0]=4096,[5]=4096,[10]=4096,[15]=4096};
void ref33(struct Mtx33 *p) { memcpy(p,i43,36); }
void ref43(struct Mtx43 *p) { memcpy(p,i43,48); }
void ref44(struct Mtx44 *p) { memcpy(p,i44,64); }

static unsigned char ref[8192];
static void word(int at,unsigned x) { memcpy(ref+at,&x,4); }
static void half(int at,unsigned short x) { memcpy(ref+at,&x,2); }
static void table(void) {
    memset(ref+0x330,0,16);
    memset(ref+0x360,0,96);
    word(0x4d0,0);
}
static int registers(void) {
    for (unsigned i=0;i<65536;i++) {
        unsigned shift=(i/2)%11, mode=i%2;
        half(0x60,i);
        memcpy(host_io,ref,sizeof ref);
        G3X_SetFog(1,mode,shift,(short)i);
        half(0x60,(i&0xc0bf) | shift*256 | mode*64 | 128);
        half(0x35c,i);
        CHECK(!memcmp(ref,host_io,0x64) && !memcmp(ref+0x358,host_io+0x358,8));
        G3X_SetFog(0,1,7,0);
        ref[0x60]&=127;
        ref[0x61]&=207;
        unsigned a=(i>>3)&31, id=i>>10;
        G3X_SetClearColor(i&32767,a,(short)(32767-(i&32767)),id,i>>15);
        word(0x350,i+a*65536+id*16777216);
        half(0x354,32767-(i&32767));
        CHECK(!memcmp(ref,host_io,sizeof ref));
    }
    for (int n=1;n<=2;n++) {
        memset(ref,85*n,sizeof ref);
        memcpy(host_io,ref,sizeof ref);
        G3X_InitTable();
        table();
        CHECK(!memcmp(ref,host_io,sizeof ref));
        for (int j=0;j<32;j++) CHECK(!pc_shininess_table()[j]);
        memset(ref,85*n,sizeof ref);
        memcpy(host_io,ref,sizeof ref);
        memset(expected,85*n,sizeof expected);
        memcpy(gG3dGlobal,expected,sizeof expected);
        *camera_status_port()=0x40008000;
        if (n==1) G3X_Init();
        else {
            NNS_G3dInit();
            ref_global();
            memcpy(expected+2,&gG3dGlobal_ProjectionMatrix,64);
            memcpy(expected+19,&gNNS_G3dGlb_CameraMtx,48);
            memcpy(expected+47,&gG3dGlobal_ModelRotation,36);
        }
        CHECK(!memcmp(gG3dGlobal,expected,sizeof expected));
        table();
        memset(ref+0x400,0,16);
        word(0x504,0); half(0x60,16); word(0x600,0x80000000); word(16,0);
        word(0x440,2); word(0x454,0); ref[0x601]&=0x40;
        memset(ref+0x350,0,14); half(0x354,32767); ref[8]&=252;
        word(0x4a4,0x1f0080); word(0x4a8,0); word(0x4ac,0);
        CHECK(*camera_status_port()==0x80000000 && !memcmp(ref,host_io,sizeof ref));
    }
    return 0;
}
static int stacks(void) {
    int a[16],b[16];
    for (int i=0;i<16;i++) { a[i]=31+i; b[i]=57-i; }
    for (int op=0;op<3;op++) for (int pj=0;pj<=1;pj++) for (int pv=0;pv<32;pv++) {
        camera_load(0,a,16);
        if (pj) { camera_push_projection(); camera_load(0,b,16); }
        camera_load(2,b,12);
        if (pv%2) camera_load(2,a,12);
        for (int i=0;i<pv;i++) camera_push_view();
        for (int m=1;m<=3;m++) {
            host_io[0x440]=m;
            G3_LoadMtx43(m==2?b:a);
            CHECK(!memcmp(camera_view(),m==1?a:b,48) && !memcmp(camera_vectors(),m==1 && pv%2?a:b,36));
        }
        for (int i=0;i<16;i++)
            CHECK(camera_texture()[i]==(i%4==3?(i==15?4096:0):a[i-i/4]));
        memset(host_io+0x4a4,0xab,12);
        host_io[0x601]=0x80 | (pj<<5) | pv;
        *camera_status_port()=0x80000000u | ((unsigned)host_io[0x601]<<8);
        host_io[0x61]=0xff;
        if (!op) G3X_InitMtxStack();
        else if (op==1) G3d_ResetMatrixStacks();
        else G3d_ResetDrawingState();
        CHECK(!memcmp(camera_projection(),op?a:i44,64) && !memcmp(camera_texture(),i44,64));
        CHECK(!memcmp(camera_view(),i43,48) && !memcmp(camera_vectors(),i43,36));
        CHECK(host_io[0x61]==(op==2?0xcf:0xff));
        CHECK(host_io[0x440]==2 && host_io[0x601]==0);
        CHECK(*camera_status_port()==0x80000000);
        G3_LoadMtx43(b);
        CHECK(!memcmp(camera_view(),b,48) && !memcmp(camera_vectors(),b,36));
        if (op==2) CHECK(!memcmp(host_io+0x4a4,(int[]){0x1f0080,0,0},12));
    }
    return 0;
}
#include "review_gx_camera.inc"
int main(void) {
    int ortho=projection_cases(0), perspective=projection_cases(1), view=look_cases();
    CHECK(!ortho && !perspective && !view);
    CHECK(!registers() && !stacks());
    for (int off=-11;off<=8;off++) {
        int in[36],out[36];
        for (int j=0;j<36;j++) in[j]=out[j]=37*j+11;
        for (int j=0;j<12;j++) out[12+off+j]=j<9?in[12+j/3+3*(j%3)]:0;
        Matrix_TransposeBasis(in+12,in+12+off);
        CHECK(!memcmp(in,out,sizeof in));
    }
    for (unsigned i=0;i<65536;i++) {
        struct Mtx22 m;
        int x=(int)(i<<16), y=(int)i-97;
        MTX_Rot22_(&m,x,y);
        CHECK(!memcmp(&m,(int[]){y,x,(int)(0u-(unsigned)x),y},16));
        MTX_SetScale22_(&m,x,y);
        CHECK(!memcmp(&m,(int[]){x,0,0,y},16));
    }
    puts("GX OK 65536 register patterns, 192 resets, 768 loads, 20 aliases, 131072 Thumb matrices");
    return 0;
}
