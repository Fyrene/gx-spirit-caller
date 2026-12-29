/* Compile the five unmodified EUR controls against independent object graphs. */
#include "object_update.h"
#include <stdio.h>
#include <string.h>
#define Object3d_SetNodeAnimationMode R0func_0200f044
#include "../../src/main/Object3d_SetNodeAnimationMode.c"
#undef Object3d_SetNodeAnimationMode
#define Object3d_SetMatrixAnimationMode R1func_0200f13c
#define Entry R1Entry
#define Obj R1Obj
#include "../../src/main/Object3d_SetMatrixAnimationMode.c"
#undef Object3d_SetMatrixAnimationMode
#undef Entry
#undef Obj
#define Object3d_SetColourAnimationMode R2func_0200f2ac
#define Entry R2Entry
#define Obj R2Obj
#define Data R2Data
#define Group R2Group
#define Cell R2Cell
#include "../../src/main/Object3d_SetColourAnimationMode.c"
#undef Object3d_SetColourAnimationMode
#undef Entry
#undef Obj
#undef Data
#undef Group
#undef Cell
#define Object3d_SetTextureFrameMode R3func_0200f4b4
#define Entry R3Entry
#define Obj R3Obj
#define Data R3Data
#define Group R3Group
#include "../../src/main/Object3d_SetTextureFrameMode.c"
#undef Object3d_SetTextureFrameMode
#undef Entry
#undef Obj
#undef Data
#undef Group
#define Object3d_SetVisibilityFrameMode R4func_0200f684
#define Entry R4Entry
#define Obj R4Obj
#define Data R4Data
#define Group R4Group
#include "../../src/main/Object3d_SetVisibilityFrameMode.c"
#undef Object3d_SetVisibilityFrameMode
#undef Entry
#undef Obj
#undef Data
#undef Group
#define CHECK(x) do { if(!(x)){fprintf(stderr,"%d %s\n",__LINE__,#x);return 1;} } while(0)
#define PAIR(i,type) R##i##Entry r##i[4]; type p##i[4]; _Static_assert(sizeof r##i==sizeof p##i,"stride")
#define INIT(i) memcpy(r##i,seed,sizeof r##i); memcpy(p##i,seed,sizeof p##i)
#define CALL(i,f) do { \
    CHECK(f(&o,mode,v,l)==R##i##f(&a##i,mode,v,l)); \
    bad[i]+=memcmp(p##i,r##i,sizeof r##i)!=0; \
} while(0)
#define EMPTY(i,f) CHECK(!f(NULL,0,0,0)&&!R##i##f(NULL,0,0,0)&&!f(&o,0,0,0)&&!R##i##f(&a##i,0,0,0))
int main(void){
    Context o={0};
    Obj_0200f044 a0={0};
    R1Obj a1={0}; R2Obj a2={0}; R3Obj a3={0}; R4Obj a4={0};
    EMPTY(0,Object3d_SetNodeAnimationMode); EMPTY(1,Object3d_SetMatrixAnimationMode); EMPTY(2,Object3d_SetColourAnimationMode);
    EMPTY(3,Object3d_SetTextureFrameMode); EMPTY(4,Object3d_SetVisibilityFrameMode);
    PAIR(1,AnimEntry); PAIR(2,TileEntry); PAIR(3,TrackEntry); PAIR(4,TrackEntry);
    int simple=1;
    o.simple=&simple; a0.f80=1;
    unsigned count=3;
    AnimData anim={.count=3};
    a1.count=&count; a1.entries=r1; o.animdata=&anim; o.animentries=p1;

    Cell cells[3][13],*cp[3][13];
    R2Cell rc[3][13],*rp[3][13];
    TileGroup groups[3],*gp[3]; R2Group rg[3],*rgp[3];
    for(int i=0;i<3;i++){
        gp[i]=&groups[i]; groups[i].cells=cp[i];
        rgp[i]=&rg[i]; rg[i].cells=rp[i];
        for(int j=0;j<13;j++){
            cp[i][j]=&cells[i][j]; rp[i][j]=&rc[i][j];
            rc[i][j].width=cells[i][j].width=j+i;
            rc[i][j].height=cells[i][j].height=(j+5*i)%13;
        }
    }
    TileData td={3,gp}; R2Data rd={3,rgp};
    a2.data=&rd; a2.entries=r2; o.tiledata=&td; o.tileentries=p2;
    unsigned short t[3][5]={{0},{0,1,7},{0,2,2,11,512}};
    TrackA ta[3],*pa[3]; TrackB tb[3],*pb[3];
    R3Group ga[3],*ra[3]; R4Group gb[3],*rb[3];
    for(int i=0;i<3;i++){
        pa[i]=&ta[i]; pb[i]=&tb[i]; ra[i]=&ga[i]; rb[i]=&gb[i];
        ta[i].count=tb[i].count=ga[i].count=gb[i].count=2*i+1;
        ta[i].lengths=tb[i].lengths=ga[i].values=gb[i].times=t[i];
    }
    R3Data da={3,ra}; R4Data db={3,rb};
    TrackDataA xa={3,pa}; TrackDataB xb={3,pb};
    a3.data=&da; a3.entries=r3; o.trackdataA=&xa; o.trackentriesA=p3;
    a4.data=&db; a4.entries=r4; o.trackdataB=&xb; o.trackentriesB=p4;
    int bad[5]={0},cases=0;
    unsigned seed[56];
    const int vals[]={-1,0,1,2,6,7,10,11,12,23,24,131,132,511,512,1023,1024,32768,65535};
    for(unsigned k=0;k<256;k++){
        for(unsigned j=0;j<56;j++) seed[j]=(k+j*13)*0x01010101u;
        for(int mode=0;mode<=8;mode++) for(int l=-1;l<=1;l++)
        for(unsigned n=0;n<sizeof vals/sizeof *vals;n++){
            int v=vals[n];
            INIT(1); INIT(2); INIT(3); INIT(4);
            memcpy(&o.simpleflags,seed,4); memcpy((char *)&a0+0x84,seed,4);
            CHECK(Object3d_SetNodeAnimationMode(&o,mode,v,l)==R0func_0200f044(&a0,mode,v,l));
            bad[0]+=memcmp(&o.simpleflags,(char *)&a0+0x84,4)!=0;
            CALL(1,Object3d_SetMatrixAnimationMode); CALL(2,Object3d_SetColourAnimationMode);
            CALL(3,Object3d_SetTextureFrameMode); CALL(4,Object3d_SetVisibilityFrameMode);
            cases++;
        }
    }
    printf("%d mode cases each, differences %d %d %d %d %d\n",cases,bad[0],bad[1],bad[2],bad[3],bad[4]);
    return !!(bad[0]|bad[1]|bad[2]|bad[3]|bad[4]);
}
