#include <stdio.h>
#include <string.h>
#include "camera_ports.h"
struct Vec { int x,y,z; };
extern void G3i_OrthoW_(int,int,int,int,int,int,int,int,int *);
extern void G3i_PerspectiveW_(int,int,int,int,int,int,int,int *);
extern void G3i_LookAt_(struct Vec *,struct Vec *,struct Vec *,int,int *);
typedef struct Obj {
    int m[12],mtx2[12];
    char pad[0xac-0x60];
    void (*onInit)(struct Obj *);
} Obj;
extern int Object3d_SetOrthographicView(Obj *);
#define CHECK(x) do { if (!(x)) { fprintf(stderr,"camera failure %d\n",__LINE__); return 1; } } while(0)
typedef struct {
    char pad[0x68]; struct Vec eye,target,up,offset; char gap[0x36];
    unsigned short active:1, rest:15;
} Camera;
extern int Script_ApplyCamera(Camera *);
extern void Matrix_TransposeBasis(int *,int *);
extern void MTX_TransApply44(int *,int *,int,int,int);
extern int gScriptCameraMatrix[12];
/* Test-only backing for the two original accessors. */
_Alignas(16) char gObject3dViews[2*0xb8];
_Alignas(16) unsigned char gScriptShared[0x3478+48];
int check_camera(void) {
    Obj o={0};
    CHECK(Object3d_SetOrthographicView(&o)==1 && !memcmp(o.m,o.mtx2,sizeof o.m));
    CHECK(o.m[0]==32768 && o.m[4]==-37449 && o.m[8]==-4096);
    int m[16];
    for (int scale=2048;scale<=8192;scale*=2) {
        int expected[]={scale,0,0,0,0,scale,0,0,0,0,-scale,0,0,0,-2*scale,scale};
        G3i_OrthoW_(4096,-4096,-4096,4096,4096,12288,scale,1,m);
        CHECK(!memcmp(m,expected,sizeof m) && !memcmp(m,camera_projection(),sizeof m));
        int p[]={scale/2,0,0,0,0,scale,0,0,0,0,-2*scale,-scale,0,0,-3*scale,0};
        G3i_PerspectiveW_(2048,2048,8192,4096,12288,scale,0,m);
        CHECK(!memcmp(m,p,sizeof m) && !memcmp(expected,camera_projection(),sizeof m));
        G3i_PerspectiveW_(2048,2048,8192,4096,12288,scale,1,NULL);
        CHECK(!memcmp(p,camera_projection(),sizeof m));
    }
    struct Vec eye={4096,8192,12288},up={0,4096,0},target={4096,8192,0};
    int view[]={4096,0,0,0,4096,0,0,0,4096,-4096,-8192,-12288};
    G3i_LookAt_(&eye,&up,&target,1,m);
    CHECK(!memcmp(view,m,sizeof view) && !memcmp(view,camera_view(),sizeof view));
    int transpose[]={1,2,3,4,5,6,7,8,9,10,11,12};
    int wanted[]={1,4,7,2,5,8,3,6,9,0,0,0};
    Matrix_TransposeBasis(transpose,transpose);
    CHECK(!memcmp(transpose,wanted,sizeof wanted));
    Camera cam={.eye={-256,512,768},.target={-256,512,0},.up={0,4096,0},.offset={256,0,0}};
    CHECK(Script_ApplyCamera(&cam)==1 && !memcmp(view,camera_view(),sizeof view));
    cam.active=1;
    CHECK(Script_ApplyCamera(&cam)==1 && cam.eye.x==-256 && cam.offset.x==256);
    view[9]=0;
    CHECK(!memcmp(view,camera_view(),sizeof view));
    CHECK(!memcmp(view,gObject3dViews,48) && !memcmp(view,gObject3dViews+48,48));
    view[10]=view[11]=0;
    CHECK(!memcmp(view,gScriptCameraMatrix,48) && !memcmp(view,gScriptShared+0x3478,48));
    CHECK(camera_projection()[11]==-4096 && camera_projection()[5]==7094);
    for (int i=0;i<16;i++) CHECK(camera_texture()[i]==(i%5==0 ? 4096 : 0));
    int identity[16]; memcpy(identity,camera_texture(),sizeof identity);
    MTX_TransApply44(identity,m,1024,2048,4096);
    CHECK(!memcmp(m,identity,48) && m[12]==1024 && m[13]==2048 && m[14]==4096 && m[15]==4096);
    puts("OK scene camera, in-place transpose, texture identity and translation");
    puts("OK original ortho caller, perspective, view and matrix load destinations");
    return 0;
}

extern void G3_MultMtx33(const void *),G3_MultMtx43(const void *);
extern int G3X_GetVectorMtx(int *);
int check_commands(void) {
    const int base[]={4096,0,0,0,8192,0,0,0,4096,1,2,3};
    const int turn[]={0,4096,0,-4096,0,0,0,0,4096};
    const int move[]={4096,0,0,0,4096,0,0,0,4096,4096,8192,-4096};
    const int result[]={0,8192,0,-4096,0,0,0,0,4096,-8191,8194,-4093};
    int output[10]={0};
    camera_load(2,base,12);
    G3_MultMtx33(turn);
    CHECK(!memcmp(camera_view()+9,base+9,12));
    G3_MultMtx43(move);
    CHECK(!memcmp(camera_view(),result,sizeof result));
    *camera_status_port()=0x08000000;
    CHECK(G3X_GetVectorMtx(output)==-1 && output[1]==0);
    *camera_status_port()=0;
    CHECK(G3X_GetVectorMtx(output)==0 && !memcmp(output,result,36) && !output[9]);
    puts("OK G3 3x3 and 4x3 commands, translated view, vector read and busy flag");
    return 0;
}
