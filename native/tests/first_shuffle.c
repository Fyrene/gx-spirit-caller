#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "game/ov002_duel.h"
extern unsigned char gOv002_DuelInfo[],gOv002_PileViews[],gOv002_CommandQueue[],gSave[];
extern void Ov002_InitPileView(void *,int,int);
extern int Ov002_InitDuel(void);
#define REQUIRE(test) do { if (!(test)) { fprintf(stderr,"shuffle failure line %d\n",__LINE__); return 1; } } while(0)
int main(int argc,char **argv) {
    extern int duel_records_load(const char *);
    REQUIRE(argc==3 && duel_records_load("build/duel-records.bin"));
    FILE *f=fopen(argv[1],"rb");
    REQUIRE(f && fread(gOv002_DuelInfo,1,0x22c,f)==0x22c && fread(gSave+4,1,4,f)==4);
    REQUIRE(fgetc(f)==EOF && !fclose(f));
    for(int side=0;side<2;side++) {
        unsigned counts[3];
        memcpy(counts,gOv002_DuelInfo+20+264*side,12);
        REQUIRE(counts[0] && counts[0]<=80 && counts[2]<=30);
        for(int i=0;i<4;i++) Ov002_InitPileView(gOv002_PileViews+(side*4+i)*44,side,i+12);
    }
    REQUIRE(Ov002_InitDuel()==1);
    _Static_assert(sizeof(Ov002Player)==0x868,"player view");
    f=fopen(argv[2],"wb");
    REQUIRE(f && fwrite(&gOv002_Duel,1,0x1dc0,f)==0x1dc0);
    REQUIRE(fwrite(gOv002_CommandQueue,1,0x81c,f)==0x81c && !fclose(f));
    return 0;
}
