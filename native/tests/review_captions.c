#include "font.h"
#include "field_draw.h"
#include "card_storage.h"
#include "card_readers.h"
#include "card.h"
#include "display_regs.h"
#include <nitro/g2.h>
#include <stdio.h>
#include <string.h>
extern void Text_LoadFonts(int),Text_FreeFonts(void);
typedef struct { unsigned short player:1,type:5,sub:8,rest:2; } Input;
extern void func_ov002_022ab0a4(int *,unsigned),eur_022ab0a4(int *,unsigned);
extern void func_ov002_022ab294(int *,Input *),eur_022ab294(int *,Input *);
extern int data_ov002_022cd73c[];
#include "game/ov002_duel.h"
#include <stddef.h>
_Static_assert(sizeof(Ov002Player)==0x868 && offsetof(Ov002Player,extraCount)==24 &&
               offsetof(Ov002Player,deckCount)==16 && offsetof(Ov002Player,graveCount)==20 &&
               offsetof(Ov002Player,removedCount)==28 && offsetof(TextState,x)==8,"EUR views");
#define CHECK(x) do { if(!(x)){fprintf(stderr,"%d %s at %d\n",__LINE__,#x,total);return 1;} } while(0)
static int total,scrolled;
static int pair(int *self,unsigned value,Input *zone){
    int copy[8];
    memcpy(copy,self,sizeof copy);
    unsigned char tiles[8192],map[2048],prev[8192],old[2048];
    void *base=Vram_GetBankBaseCD(),*screen=G2S_GetBG0ScrPtr();
    memcpy(prev,base,sizeof prev);
    memcpy(old,screen,sizeof old);
    TextState start=gTextState;
    unsigned colour=gTextSettings.colour;
    if(zone)eur_022ab294(copy,zone);else eur_022ab0a4(copy,value);
    TextState after=gTextState;
    unsigned ink=gTextSettings.colour;
    memcpy(tiles,base,sizeof tiles);
    memcpy(map,screen,sizeof map);
    memcpy(base,prev,sizeof prev);
    memcpy(screen,old,sizeof old);
    gTextState=start;
    gTextSettings.colour=colour;
    if(zone)func_ov002_022ab294(self,zone);else func_ov002_022ab0a4(self,value);
    CHECK(!memcmp(self,copy,sizeof copy) && !memcmp(&after,&gTextState,sizeof after));
    CHECK(!memcmp(tiles,base,sizeof tiles) && !memcmp(map,screen,sizeof map));
    CHECK(ink==gTextSettings.colour);
    if(self[6]>0) scrolled++;
    total++;
    return 0;
}
int main(int argc,char **argv){
    CHECK(argc==2 && card_open_eur(argv[1]));
    DuelCardTables cards={0};
    pc_bind_card_tables(&cards);
    Text_LoadFonts(0x84);
    REG_DB_BG0CNT=0x1c80;
    CHECK((char *)G2S_GetBG0ScrPtr()-(char *)Vram_GetBankBaseCD()==0xe000);
    for(int lang=0;lang<6;lang++){
        gSave.language=lang;
        CardData_Load(lang);
        Text_SetLanguage(lang);
        for(unsigned page=0;page<4;page++){
            *((u8 *)&gSave+4)=(*((u8 *)&gSave+4)&~24u)|(page<<3);
            int self[8]={0,21,35,43,0,0,0,8};
            for(unsigned i=1;i<1460;i++){
                unsigned id=Card_GetId(i);
                CHECK(!pair(self,id|((i%3==0?0:i%3+1)<<16),NULL));
            }
            CHECK(!pair(self,4507,NULL));
            static const unsigned char blank[0x1f00]={0};
            CHECK(memcmp((u8 *)Vram_GetBankBaseCD()+64,blank,sizeof blank));
            int ticks=self[4]*8+96;
            for(int i=0;i<ticks;i++)CHECK(!pair(self,4507,NULL));
            CHECK(self[5]==0 && !pair(self,0,NULL));
            int offsets[]={24,16,20,28};
            for(int side=0;side<2;side++)for(int player=0;player<2;player++)
            for(int type=12;type<=15;type++)for(int n=0;n<4;n++){
                int count=(int[]){0,1,39,60}[n];
                data_ov002_022cd73c[1]=side;
                memcpy((u8 *)&data_ov002_022cf16c+offsets[type-12]+player*0x868,&count,4);
                Input in={player,type,0xff,3};
                CHECK(!pair(self,0,&in) && !pair(self,0,&in));
                CHECK(*self==-(10+(type-12)*2+(player!=side)+count*256));
            }
        }
        CardData_Free();
    }
    Text_FreeFonts();
    CHECK(scrolled);
    printf("%d caption comparisons (%d scrolled)\n",total,scrolled);
}
