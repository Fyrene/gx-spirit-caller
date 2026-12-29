#include "gfd.h"
#include <stdio.h>
#define CHECK(x) do { if (!(x)) { fprintf(stderr,"VRAM failure %d\n",__LINE__);return 1; } } while(0)
int check_gfd(void) {
    Slot *slots=gGfdFrmTexVramRegions;
    for (int count=1;count<=4;count++) {
        NNS_GfdInitFrmTexVramManager(count,1);
        CHECK(gNNS_GfdTexVramAllocFunc && gGfdFreeTexVramFunc && gGfdPairedTextureSearchOrder[1]==slots+3);
        CHECK(gGfdNormalTextureSearchOrder[2]==slots+(count<=2 ? 2 : 0));
        for (int i=0;i<5;i++) {
            CHECK(slots[i].enabled==(i<count+(count>1)));
            CHECK(!slots[i].start && slots[i].end==((i==1 || i==2)?65536:131072));
        }
        CHECK(gNNS_GfdTexVramAllocFunc(32,1)==(count>1 ? 0x80020000u : 0));
        if (count>1) CHECK(slots[0].start==32 && slots[1].start==16);
        CHECK(gNNS_GfdTexVramAllocFunc(0x7fff0,0)==0);
        CHECK(gNNS_GfdTexVramAllocFunc(17,0)!=0);
        NNS_GfdResetFrmTexVramState();
        CHECK(slots[0].start==0 && slots[0].end==131072 && gGfdFreeTexVramFunc()==0);
    }
    NNS_GfdInitFrmPlttVramManager(65536,1);
    CHECK(gGfdPlttVramAlloc && gGfdFreePlttVram);
    CHECK(gGfdPlttVramAlloc(1,1,1)==65536 && gGfdFrmPlttVramState.cur==8);
    CHECK(gGfdPlttVramAlloc(1,0,1)==65538 && gGfdFrmPlttVramState.cur==24);
    CHECK(gGfdPlttVramAlloc(16,0,0)!=0 && gGfdFrmPlttVramState.end==65520);
    CHECK(gGfdPlttVramAlloc(65536,0,0)==0 && gGfdFreePlttVram()==0);
    NNS_GfdResetFrmPlttVramState();
    CHECK(!gGfdFrmPlttVramState.cur && gGfdFrmPlttVramState.end==65536);
    puts("OK EUR texture and palette allocation, both directions, limits and reset");
    return 0;
}
