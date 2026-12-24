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
extern int Ov002_IsTargetStillThere(void *,int,int *);
extern unsigned short Ov002_GetTargetSlot(void *,int);
extern unsigned short data_ov002_022ce720[];
extern unsigned data_ov002_022d0250[];
static int check_targets(void) {
    unsigned short node[10]={0};
    node[9]=127;
    memset(&data_ov002_022cf16c,0,sizeof data_ov002_022cf16c);
    for(int side=0;side<2;side++) for(int zone=0;zone<=10;zone++) {
        Ov002CardWord *card=&data_ov002_022cf16c.players[side].slots[zone].card;
        card->player=side^1;
        card->index=7+zone;
        int copy=2*card->index+card->player;
        for(int i=0;i<133;i++) {
            unsigned short *slot=i<5?node+4+i:data_ov002_022ce720+((127+i-5)%128);
            *slot=side|(zone<<1)|(copy<<5)|((i&3)<<14);
            int packed=side|(zone<<8),out=-1;
            node[3]=(i+1)<<((i&1)*8);
            data_ov002_022d0250[copy]=(i&3)<<13;
            card->id=501;
            REQUIRE(Ov002_GetTargetSlot(node,i)==packed);
            REQUIRE(Ov002_IsTargetStillThere(node,i,&out) && out==packed);
            data_ov002_022d0250[copy]^=1<<13;
            REQUIRE(!Ov002_IsTargetStillThere(node,i,NULL));
            data_ov002_022d0250[copy]^=1<<13;
            card->index++;
            REQUIRE(!Ov002_IsTargetStillThere(node,i,NULL));
            card->index--;
            node[3]=i;
            REQUIRE(!Ov002_IsTargetStillThere(node,i,NULL));
            node[3]=i+1;
            card->id=0;
            REQUIRE(!Ov002_IsTargetStillThere(node,i,NULL));
            *slot=0;
            data_ov002_022d0250[copy]=0;
        }
    }
    puts("2926 local and wrapped targets, count, identity, state and empty slots OK");
    return 1;
}
int check_card_query(void) {
    REQUIRE(check_targets());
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
