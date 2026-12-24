#include <stdio.h>
#include <stdint.h>
#include <string.h>
#include "camera_ports.h"
extern unsigned gG3dGlobal[];
extern int *NNS_G3dGlbGetInvV(void);
extern void NNS_G3dGlbInit(void),G3X_InitMtxStack(void);
extern void G3X_SetClearColor(int,int,short,int,int);
extern void NNS_G3dGlbLightVector(unsigned,int,int,int),NNS_G3dGlbLightColor(unsigned,unsigned);
extern void NNS_G3dGlbMaterialColorDiffAmb(int,int,int),NNS_G3dGlbMaterialColorSpecEmi(int,int,int);
extern unsigned char host_io[];
#define CHECK(x) do { if (!(x)) {fprintf(stderr,"G3 failure %d\n",__LINE__);return 1;} } while(0)
int check_g3(void) {
    G3X_InitMtxStack();
    G3X_SetClearColor(0,31,32767,63,0);
    unsigned colour;
    short depth;
    memcpy(&colour,host_io+0x350,4);
    memcpy(&depth,host_io+0x354,2);
    CHECK(colour==0x3f1f0000 && depth==32767);
    NNS_G3dGlbInit();
    unsigned *g=gG3dGlobal;
    CHECK(g[0]==0x17101610 && g[0xa0/4]==0xbfff0000 && g[0x260/4]==0xfffff000);
    CHECK(!memcmp(g+2,camera_projection(),64) && !memcmp(g+19,camera_view(),48));
    for (int i=0;i<9;i++) CHECK(g[47+i]==(i%4 ? 0 : 4096));
    for (int i=0;i<4;i++) {
        NNS_G3dGlbLightColor(i,31+i);
        NNS_G3dGlbLightVector(i,8,-8,0);
        CHECK(g[42+i]==((unsigned)i<<30 | (31u+i)));
        CHECK(g[32+i]==((unsigned)i<<30 | 0xffc01));
    }
    NNS_G3dGlbMaterialColorDiffAmb(31,42,1);
    NNS_G3dGlbMaterialColorSpecEmi(65,76,0);
    CHECK(g[37]==0x2a801f && g[38]==0x4c0041);
    int *inv=NNS_G3dGlbGetInvV();
    CHECK((void *)inv==(void *)(g+64) && !memcmp(inv,camera_view(),48));
    CHECK((g[63]&8) && inv==NNS_G3dGlbGetInvV());
    NNS_G3dGlbInit();
    CHECK(!(g[63]&8) && g[42]==0x7fff);
    puts("OK G3D shared projection, view, inverse, lighting, material and reset");
    return 0;
}
