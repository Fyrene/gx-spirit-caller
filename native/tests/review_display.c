/* EUR addresses are relative to 021a18b8. Check the entire geometry
 * record after each edit and every scroll register in both engines. */
#include "game/ov000_story.h"
#include "nitro/g2.h"
#include <stdio.h>
#include <string.h>

extern unsigned gG3dGlobal[0x264/4];
extern unsigned char host_io[8192];
extern void NNS_G3dGlbInit(void);
extern int *NNS_G3dGlbGetInvV(void);
extern void NNS_G3dGlbLightVector(unsigned,int,int,int);
extern void NNS_G3dGlbLightColor(unsigned,unsigned);
extern void NNS_G3dGlbMaterialColorDiffAmb(int,int,int);
extern void NNS_G3dGlbMaterialColorSpecEmi(int,int,int);
extern void Layer_SetScroll(unsigned,unsigned,unsigned);
#define CHECK(x) do { if (!(x)) { fprintf(stderr,"%d %s\n",__LINE__,#x); return 1; } } while (0)

static int geometry(void) {
    unsigned expected[0x264/4];
    unsigned *g=gG3dGlobal;
    memset(g,0x55,sizeof expected);
    NNS_G3dGlbInit();
    CHECK(g[0]==0x17101610 && g[0x7c/4]==0x32323232 && !g[0xfc/4]);
    for (int i=0;i<16;i++) CHECK(g[2+i]==(i%5 ? 0u : 4096u));
    for (int i=0;i<12;i++) CHECK(g[19+i]==(i<9 && i%4==0 ? 4096u : 0u));
    for (int i=0;i<9;i++) CHECK(g[47+i]==(i%4 ? 0u : 4096u));
    memcpy(expected,g,sizeof expected);
    for (unsigned i=0;i<4;i++) {
        for (unsigned v=0;v<=65535;v++) {
            int x=(int)v-32768, y=32767-(int)v, z=(int)(v^0xa5a5)-32768;
            expected[32+i]=((unsigned)x>>3&1023) | (((unsigned)y>>3&1023)<<10) |
                           (((unsigned)z>>3&1023)<<20) | (i<<30);
            NNS_G3dGlbLightVector(i,x,y,z);
            CHECK(!memcmp(g,expected,sizeof expected));
            expected[42+i]=v|(i<<30);
            NNS_G3dGlbLightColor(i,v);
            CHECK(!memcmp(g,expected,sizeof expected));
        }
    }
    for (unsigned v=0;v<=65535;v++) {
        unsigned lo=(v^0x1234)&0x7fff;
        expected[37]=lo|(v<<16)|((v&1)<<15);
        NNS_G3dGlbMaterialColorDiffAmb(lo,v,v&1);
        CHECK(!memcmp(g,expected,sizeof expected));
        expected[38]=lo|(v<<16)|((v&2)<<14);
        NNS_G3dGlbMaterialColorSpecEmi(lo,v,v&2);
        CHECK(!memcmp(g,expected,sizeof expected));
    }
    for (int i=-4;i<=4;i++) {
        g[63]&=~8u;
        g[28]=i*4096;
        int *inv=NNS_G3dGlbGetInvV();
        CHECK(inv==(int *)(g+64) && inv[9]==-i*4096 && (g[63]&8));
        g[28]=0;
        CHECK(inv==NNS_G3dGlbGetInvV() && inv[9]==-i*4096);
    }
    return 0;
}

static int layers(void) {
    unsigned char expected[8192]={0};
    memset(host_io,0,sizeof expected);
    for (unsigned bank=0;bank<2;bank++)
    for (unsigned layer=0;layer<4;layer++) {
        unsigned offset=4096*bank+9+2*layer;
        host_io[offset]=expected[offset]=1+layer+bank*4;
    }
    for (unsigned i=0;i<=10;i++) {
        void *maps[]={G2_GetBG0ScrPtr(),G2_GetBG1ScrPtr(),G2_GetBG2ScrPtr(),G2_GetBG3ScrPtr(),NULL,
                      G2S_GetBG0ScrPtr(),G2S_GetBG1ScrPtr(),G2S_GetBG2ScrPtr(),G2S_GetBG3ScrPtr(),NULL,NULL};
        CHECK(Layer_GetMap(i)==maps[i]);
        for (unsigned x=0;x<1024;x++) {
            unsigned y=~x;
            if (i<9 && i!=4) {
                unsigned value=(x&511)|((y&511)<<16);
                memcpy(expected+(i<4 ? 16+i*4 : 0x1010+(i-5)*4),&value,4);
            }
            Layer_SetScroll(i,x,y);
            CHECK(!memcmp(expected,host_io,sizeof expected));
        }
    }
    return 0;
}
static int fades(void) {
    for (int frames=0;frames<=510;frames++)
    for (int out=0;out<2;out++)
    for (int white=0;white<2;white++) {
        memset(&gOv000_Screens,0,sizeof gOv000_Screens);
        int step=frames ? (510+frames)/(2*frames) : 255;
        if (out) Ov000_FadeOut(white,frames);
        else Ov000_FadeIn(white,frames);
        int left=255;
        do {
            int bright=(out ? 255-left : left)*16/255;
            for (int i=0;i<2;i++)
                CHECK(gOv000_Screens.states[i].brightness==(white ? bright : -bright));
            left=left>step ? left-step : 0;
            CHECK(gOv000_Fade.left==left && gOv000_Fade.step==step);
            if (left) Ov000_UpdateFade();
        } while (left);
    }
    return 0;
}
int main(void) {
    CHECK(!geometry() && !layers() && !fades());
    puts("EUR geometry 655360 writes, 11264 scrolls, 2044 fades");
    return 0;
}
