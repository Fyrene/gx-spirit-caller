#include <stdio.h>
#include "build/duel_background.h"
#include <string.h>
#include "game/ov002_duel.h"
#include "game/ov002_card_tables.h"
extern CardListFunction Ov002_ListCardsForBigEye,func_ov002_022483ac;
CardListEntry data_ov002_022cad34[391]={
#include "build/test-card-list.inc"
};
extern int data_ov002_022cdc78[],data_ov002_022cdc88[];
extern unsigned short data_ov002_022ce088[];
extern int Ov002_CountListableCards(int,int,int),Ov002_ListCards(int,int,int);
extern int func_ov002_021ff46c(void *,int);
extern void func_ov002_021afb64(int),func_ov002_021aff4c(int,int);
extern int *Ov002_GetChosenListCard(void);
#define REQUIRE(x) do { if (!(x)) { fprintf(stderr,"query line %d %s\n",__LINE__,#x);return 0;} } while(0)
extern void *Ov002_GetCardWordByCopy(int),*Ov002_GetCardWord(int,int,int);
extern unsigned Ov002_FindCard(unsigned);
extern int func_ov002_0226db7c(int,int),Ov002_CountInHand(int,int);
int check_card_query(void) {
    struct { DuelBackgroundLoad load; unsigned long long guard; } block;
    memset(&block,255,sizeof block);
    REQUIRE(!DuelBackground_Init(&block.load));
    REQUIRE(!block.load.file && !block.load.map && !block.load.tileOffset);
    REQUIRE(block.load.width==32 && block.load.height==32 && !block.load.bottom);
    REQUIRE(block.guard==~0ULL);
    int map[16]={7};
    block.load.map=(intptr_t)map;
    block.load.layer=8;
    block.load.extendedSlot=7;
    block.load.paletteOffset=0x600;
    REQUIRE((int *)block.load.map==map && !block.load.tileOffset);
    REQUIRE(!DuelBackground_Init(&block.load) && !block.load.map && !block.load.layer);
    puts("Full-width background loader initialization and map storage OK");
    int key=0x1051;
    int idx=func_ov002_02253638(key);
    REQUIRE(idx>=0 && data_ov002_022cad34[idx].function==Ov002_ListCardsForBigEye);
    memset(&data_ov002_022cf16c,0,sizeof data_ov002_022cf16c);
    for(int player=0;player<2;player++) {
        Ov002Player *p=data_ov002_022cf16c.players+player;
        unsigned short q[]={key,player};
        p->handCount=1;
        p->deckCount=0;
        REQUIRE(!func_ov002_021ff46c(q,0));
        for(int i=0;i<7;i++) p->deck[i].id=123+10*player+i;
        for(int n=1;n<=7;n++) {
            p->deckCount=n;
            int count=n<5?n:5;
            data_ov002_022cdc78[3]=11;
            REQUIRE(Ov002_CountListableCards(player,key,0)==count);
            REQUIRE(data_ov002_022cdc78[3]==11 && func_ov002_021ff46c(q,0)==1);
            REQUIRE(Ov002_ListCards(player,key,0)==count);
            for(int i=0;i<count;i++) {
                func_ov002_021afb64(i);
                REQUIRE(data_ov002_022cdc78[3]==count);
                REQUIRE(Ov002_GetChosenListCard()==data_ov002_022cdc88+i);
                REQUIRE((*Ov002_GetChosenListCard()&8191)==123+10*player+i);
                func_ov002_021aff4c(i,i+1);
                REQUIRE(data_ov002_022ce088[i]==(13|((i+1)<<8)));
            }
        }
        p->handCount=0;
        REQUIRE(!func_ov002_021ff46c(q,0));
    }
    memset(&data_ov002_022cf16c,0,sizeof data_ov002_022cf16c);
    for(int player=0;player<2;player++) {
        Ov002Player *p=&data_ov002_022cf16c.players[player];
        p->handCount=p->deckCount=p->graveCount=p->removedCount=p->extraCount=3;
        Ov002CardWord *zones[]={p->hand,p->extra,p->deck,p->grave,p->removed};
        for(int z=0;z<5;z++) for(int i=0;i<3;i++) {
            Ov002CardWord *word=zones[z]+i;
            word->id=501;
            word->index=1+3*z+i;
            word->player=1-player;
            unsigned copy=word->index*2+word->player;
            REQUIRE(Ov002_FindCard(copy)==(unsigned)(player|((11+z)<<8)|(i<<16)));
            REQUIRE(Ov002_GetCardWord(player,11+z,i)==word);
            Ov002CardWord *found=Ov002_GetCardWordByCopy(copy);
            REQUIRE(found==word);
            found->id=502;
            REQUIRE(word->id==502);
        }
    }
    REQUIRE(!Ov002_GetCardWordByCopy(255));
    for(int side=0;side<2;side++) {
        memset(&data_ov002_022cf16c,0,sizeof data_ov002_022cf16c);
        Ov002Player *p=data_ov002_022cf16c.players+side;
        p->hand[0].id=p->hand[1].id=0x15a3;
        p->slots[2].card.id=0x1522;
        REQUIRE(!func_ov002_0226db7c(side,0x1895));
        p->handCount=2;
        REQUIRE(Ov002_CountInHand(side,0x15a3)==2);
        REQUIRE(!func_ov002_0226db7c(1-side,0x1895));
        REQUIRE(func_ov002_0226db7c(side,0x1895)==1);
        REQUIRE(!func_ov002_0226db7c(side,0x1894));
        p->slots[2].card.id=0;
        REQUIRE(!func_ov002_0226db7c(side,0x1895));
    }
    puts("Both hand gates and field selection with absent and present cards OK");
    puts("30 original copy lookups across 5 zones, both owners and missing key OK");
    puts("Original activation, list count, rank and cursor on both sides OK");
    return 1;
}
