#include "gfd.h"
#include <stdio.h>
#define CHECK(x) do { if (!(x)) { fprintf(stderr,"VRAM failure %d\n",__LINE__);return 1; } } while(0)
int check_gfd(void) {
    Slot *slots=data_02102120;
    for (int count=1;count<=4;count++) {
        NNS_GfdInitFrmTexVramManager(count,1);
        CHECK(data_021020f4 && data_021020f8 && data_02102104[1]==slots+3);
        CHECK(data_0210210c[2]==slots+(count<=2 ? 2 : 0));
        for (int i=0;i<5;i++) {
            CHECK(slots[i].enabled==(i<count+(count>1)));
            CHECK(!slots[i].start && slots[i].end==((i==1 || i==2)?65536:131072));
        }
        CHECK(data_021020f4(32,1)==(count>1 ? 0x80020000u : 0));
        if (count>1) CHECK(slots[0].start==32 && slots[1].start==16);
        CHECK(data_021020f4(0x7fff0,0)==0);
        CHECK(data_021020f4(17,0)!=0);
        NNS_GfdResetFrmTexVramState();
        CHECK(slots[0].start==0 && slots[0].end==131072 && data_021020f8()==0);
    }
    NNS_GfdInitFrmPlttVramManager(65536,1);
    CHECK(data_021020fc && data_02102100);
    CHECK(data_021020fc(1,1,1)==65536 && data_021a08e4.cur==8);
    CHECK(data_021020fc(1,0,1)==65538 && data_021a08e4.cur==24);
    CHECK(data_021020fc(16,0,0)!=0 && data_021a08e4.end==65520);
    CHECK(data_021020fc(65536,0,0)==0 && data_02102100()==0);
    NNS_GfdResetFrmPlttVramState();
    CHECK(!data_021a08e4.cur && data_021a08e4.end==65536);
    puts("OK EUR texture and palette allocation, both directions, limits and reset");
    return 0;
}
