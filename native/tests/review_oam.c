#include "game/scene2d.h"
#include <stdio.h>
#include <string.h>

extern unsigned char host_oam[2048];
extern void NNS_G2dInitOamManagerModule(void);
extern int NNS_G2dGetNewOamManagerInstance(void *,u16,u16,u16,u16,int);
extern int G2d_ReserveSpriteSlots(SpriteManager *,u16,u16,int);
extern int NNS_G2dGetOamManagerOamCapacity(void *);
extern int NNS_G2dEntryOamManagerOam(void *,const void *,int);
extern u16 NNS_G2dEntryOamManagerAffine(void *,const void *);
extern void NNS_G2dApplyOamManagerToHW(void *);
extern void NNS_G2dResetOamManagerBuffer(void *);
#define CHECK(x) do { if (!(x)) { fprintf(stderr,"oam:%d %s\n",__LINE__,#x); return 1; } } while (0)
static unsigned char expected[2048];
static int compare(int line) {
    for (int i=0;i<2048;i++) if (host_oam[i]!=expected[i]) {
        fprintf(stderr,"line %d byte %d got %02x expected %02x\n",line,i,host_oam[i],expected[i]);
        return 1;
    }
    return 0;
}
static int run(int whole,int first,int count,int matrices) {
    SpriteManager m[2];
    Sprite input[128];
    u16 bank[2][128][4];
    NNS_G2dInitOamManagerModule();
    memset(host_oam,0x6a,2048);
    memset(expected,0x6a,2048);
    for (int s=0;s<2;s++) {
        for (int i=0;i<128;i++) for (int j=0;j<4;j++) bank[s][i][j]=0xc0;
        if (whole) CHECK(G2d_ReserveSpriteSlots(&m[s],first,count,s));
        else CHECK(NNS_G2dGetNewOamManagerInstance(&m[s],first,count,first/4,matrices,s));
    }
    for (int phase=-1;phase<4;phase++) for (int s=0;s<2;s++) {
        int start=first/4;
        int n=phase<0 ? 0 : phase==0 ? count : phase==1 ? 1 : phase==2 ? 0 : count-1;
        CHECK(NNS_G2dGetOamManagerOamCapacity(&m[s])==count);
        int used=phase==0 ? matrices : phase==1 && matrices ? 1 : 0;
        for (int k=0;k<used;k++) {
            int v[4];
            for (int j=0;j<4;j++) {
                int x=1111+100*s+4*k+j+phase;
                v[j]=(j&1) ? -16*x-1 : 16*x+15;
                bank[s][4*(start+k)+j][3]=(j&1) ? -x-1 : x;
            }
            CHECK(NNS_G2dEntryOamManagerAffine(&m[s],v)==start+k);
        }
        if (used==matrices) {
            int v[4]={1,2,3,4};
            CHECK(NNS_G2dEntryOamManagerAffine(&m[s],v)==0xfffe);
        }
        for (int i=0;i<n;i++) {
            input[i]=(Sprite){0x10200000u+256*s+i,0xa000+phase+i,0xdead};
            memcpy(bank[s][first+i],&input[i],6);
        }
        CHECK(!NNS_G2dEntryOamManagerOam(&m[s],input,count+1));
        if (n) CHECK(NNS_G2dEntryOamManagerOam(&m[s],input,n));
        CHECK(NNS_G2dGetOamManagerOamCapacity(&m[s])==count-n);
        for (int i=first;i<first+count;i++)
            memcpy(expected+1024*s+8*i,bank[s][i],whole ? 8 : 6);
        for (int i=4*start;i<4*(start+matrices);i++)
            memcpy(expected+1024*s+8*i+6,&bank[s][i][3],2);
        NNS_G2dApplyOamManagerToHW(&m[s]);
        CHECK(!compare(__LINE__));
        NNS_G2dResetOamManagerBuffer(&m[s]);
        CHECK(!compare(__LINE__));
        for (int i=first;i<first+count;i++) {
            bank[s][i][0]=0xc0;
            if (whole) {
                bank[s][i][1]=bank[s][i][3]=0;
                bank[s][i][2]=0xc0;
            }
        }
        CHECK(m[s].copyWhole==whole);
    }
    return 0;
}
int main(void) {
    SpriteManager invalid={.first=8,.last=7,.next=0};
    CHECK(!NNS_G2dGetOamManagerOamCapacity(&invalid));
    invalid.first=0; invalid.next=9;
    CHECK(!NNS_G2dGetOamManagerOamCapacity(&invalid));
    CHECK(!run(0,0,128,32));
    CHECK(!run(1,0,128,32));
    CHECK(!run(0,12,116,29));
    CHECK(!run(1,12,116,29));
    CHECK(!run(0,0,8,0));
    puts("50 OAM transfers and resets on two engines OK");
    return 0;
}
