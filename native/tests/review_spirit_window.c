#include "list/game/ov005_local.h"
#include "display_regs.h"
#include "closet/game/ov017_core.h"
#include "card.h"
#include <stdio.h>
#include <string.h>
#define CHECK(x) do { if(!(x)) {fprintf(stderr,"spirit:%d %s\n",__LINE__,#x);return 1;} } while(0)
static u32 word(const u8 *p){u32 n;memcpy(&n,p,4);return n;}
int main(int argc,char **argv)
{
    CHECK(argc==2 && card_open_eur(argv[1]));
    GX_SetGraphicsMode(1,0,0);
    GX_SetBankForBG(VRAM_A);
    GX_SetBankForBGExtPltt(VRAM_E);
    REG_BG2CNT=BG_WIDTH_512 | BG_256_COLOURS | BG_MAP(30);
    REG_BG1CNT=BG_WIDTH_512 | BG_TILES(2) | BG_MAP(28);
    gSave.language=3;
    pc_bind_card_tables(&gOv017_GameText);
    CardData_Load(gSave.language);
    GameText_Load(gSave.language);
    Text_LoadHalfWidthFonts(6);
    Text_SetLanguage(gSave.language);
    u8 *f=File_Load(gOv017_PathEffectWindow,4,0);
    CHECK(f && card_length(f)>=28);
    size_t off=16u+word(f+20);
    CHECK(off+28<=card_length(f) && !memcmp(f+off,"BGDT",4));
    unsigned width=word(f+off+16)&65535;
    CHECK(width>=32 && off+28+18*width<=card_length(f));
    u16 expect[2048];
    memset(expect,0xa5,sizeof expect);
    for(unsigned y=0;y<9;y++)for(unsigned x=0;x<32;x++){
        u16 cell;
        memcpy(&cell,f+off+28+2*(y*width+x),2);
        unsigned target=(15+y)*32+(x>=20?x-20:1024+12+x);
        expect[target]=cell+1+(2<<12);
    }
    Memory_Free(f);
    ChoiceList list={0};
    for(unsigned k=1;k<=16;k++){
        list.top=2;
        list.cursor=3;
        list.choices[5]=k;
        u16 *map=G2_GetBG2ScrPtr();
        memset(map,0xa5,sizeof expect);
        Ov017_ShowEffectWindow(&list);
        CHECK(!memcmp(map,expect,sizeof expect));
    }
    Text_FreeFonts();
    GameText_Free();
    CardData_Free();
    puts("16 spirit windows, 288 frame cells and 1760 untouched cells per window");
}
