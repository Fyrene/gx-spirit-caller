#include <stdio.h>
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
int check_card_query(void) {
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
    puts("Original activation, list count, rank and cursor on both sides OK");
    return 1;
}
