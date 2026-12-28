/* List and location consumers, populated through independent EUR offsets. */
#include "list_owner.h"
#include "command_queue.h"
#include "card_list_storage.h"
#include "game/ov002_battle.h"
#include "game/ov002_selection.h"
#include "card.h"
#include "card_storage.h"
#include "game/scene2d.h"
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include "attack/stats.h"
#include "pick/target.h"
#define CHECK(x) do { if (!(x)) { fprintf(stderr,"%d %s\n",__LINE__,#x); return 1; } } while (0)
extern int func_ov002_0228deac(int,int);
extern int func_ov002_021c38c4(int,int);
extern int func_ov002_0228dabc(int,int);
extern int Ov002_GetSlotAttack(int,int);
extern int func_ov002_0228c81c(void *,int,int,int,int);
extern int func_ov002_022576d8(void *);
extern int func_ov002_02280b74(int,int,int,int,int);
_Static_assert(offsetof(Ov002Player,hand)==0x120 && sizeof(Ov002CardWord)==4,"hand");
static int scores(void){
    Ov002Duel *d=&data_ov002_022cf16c;
    int hits=0,misses=0;
    for(int p=0;p<2;p++){
        memset(d,0,sizeof *d);
        Ov002Player *r=&d->players[p];
        for(int i=0;i<80;i++)for(unsigned copy=0;copy<256;copy++){
            unsigned raw=4507 | ((copy&1)<<13) | ((copy/2)<<22);
            memcpy(&r->hand[i],&raw,4);
            d->records[copy].id=copy%2?4007:4507;
            int level=func_ov002_021c38c4(p,copy);
            CHECK(func_ov002_0228deac(p,i)==level);
            d->records[copy].id=0;
        }
        for(int slot=0;slot<5;slot++)for(int n=0;n<3;n++){
            r->slots[slot].card.id=4507;
            r->deckCount=2;
            for(int i=0;i<2;i++)r->deck[i]=(Ov002CardWord){.id=i<n?4507:4007,.player=p,.index=i};
            data_ov002_022cdc78.count=3;
            CHECK(func_ov002_0228de34(p,slot)==n);
            CHECK(data_ov002_022cdc78.count==3);
        }
        memset(d,0,sizeof *d);
        for(int i=0;i<5;i++){
            r->slots[i].card.id=i%2?0x139c:4507;
            r->slots[i].active=1;
            d->players[1-p].slots[i].card.id=i%2?4007:4507;
            d->players[1-p].slots[i].active=1;
        }
        for(int view=0;view<2;view++){
            data_ov002_022cd524=view;
            for(int j=0;j<5;j++)for(int i=0;i<5;i++)for(int pos=0;pos<2;pos++){
                gOv002_Battle.player=1-p;
                gOv002_Battle.slot=j;
                r->slots[i].value=pos;
                int base=Ov002_GetSlotAttack(1-p,j);
                Ov002CardStats st={0};
                func_ov002_0227b090(p,i,&st);
                int expect=2*(st.attack-base);
                if(pos){
                    int diff=st.defense-base;
                    expect=1+(i%2==0)+(diff<0?diff+1:0);
                }
                CHECK(func_ov002_0228dabc(p,i)==expect);
            }
            for(int skip=-1;skip<5;skip++)for(int choice=0;choice<4;choice++){
                int best=-1;
                for(int i=0;i<5;i++)if(i!=skip){
                    Ov002CardStats st={0};
                    func_ov002_0227b090(p,i,&st);
                    int v=(choice&1)&&st.attack>0?st.attack:0;
                    if((choice&2)&&st.defense>v)v=st.defense;
                    if(v>best)best=v;
                }
                CHECK(func_ov002_02280b74(view,p,skip,choice&1,choice>>1)==best);
            }
        }
        PcTrigger t={.id=0x198e,.mode=3,.side=p};
        for(int skip=-1;skip<=10;skip++)for(int n=0;n<32;n++){
            d->randomSeed=1234+n;
            unsigned mask=func_ov002_022576d8(&t);
            if(skip>=0)mask &= ~(1u<<(16*p+skip));
            data_ov002_022cd524=p;
            int expected=func_ov002_0228c584(p,mask,1,1);
            int after=d->randomSeed;
            d->randomSeed=1234+n;
            data_ov002_022cd524=1-p;
            int got=func_ov002_0228c81c(&t,p,1,1,skip);
            CHECK(expected==got && after==d->randomSeed && data_ov002_022cd524==p);
            if(got<0)misses++;else hits++;
        }
    }
    CHECK(hits>0);
    printf("40960 hand reads, 30 list scores, 200 battle scores, 96 maxima, %d picks %d misses\n",hits,misses);
    return 0;
}
#include "replies/tests.h"
extern int Ov002_CountListableCards(int,int,int);
extern int Ov002_CountSlotMatches(int,int);
static int magical_hats(void){
    static const int hits[]={0x1386,0x1387,0x1388,0x13b5,0x154b,0x1905};
    static const int places[]={0,1,59,60,79};
    for(int p=0;p<2;p++){
        Ov002Duel *d=&data_ov002_022cf16c;
        memset(d,0,sizeof *d);
        Ov002Player *r=&d->players[p];
        gOv002_Battle=(Ov002Battle){.player=1-p,.other=p,.slot=2,.otherSlot=4};
        r->slots[4].card.id=4002;
        r->slots[5].card.id=0x12f3;
        d->players[1-p].slots[2].card.id=4002;
        r->deckCount=3;
        r->deck[0].id=r->deck[1].id=0x1460;
        r->deck[2].id=hits[0];
        data_ov002_022cdc78.count=0;
        CHECK(Ov002_CountListableCards(p,0x1362,0)>=2);
        CHECK(Ov002_CountSlotMatches(p,0x12f3)==1);
        CHECK(Ov002_GetSlotAttack(1-p,2)==Ov002_GetSlotAttack(p,4) && Ov002_GetSlotAttack(p,4)<1800);
        for(unsigned j=0;j<sizeof places/sizeof *places;j++) for(int k=0;k<6;k++){
            PcTrigger t={.id=0x1362,.side=p,.kind=18+(k&1)};
            int pos=places[j];
            r->hand[pos].id=hits[k];
            r->handCount=pos;
            CHECK(!test_func_ov002_02288aa0(&t,NULL));
            r->handCount++;
            CHECK(test_func_ov002_02288aa0(&t,NULL)==1);
            r->hand[pos].id=0;
            CHECK(!test_func_ov002_02288aa0(&t,NULL));
        }
    }
    puts("Magical Hats hand boundary and deck decoy OK");
    return 0;
}
int main(int argc,char **argv){
    CHECK(argc==2 && card_open_eur(argv[1]));
    DuelCardTables cards={0};
    pc_bind_card_tables(&cards);
    gSave.language=3;
    CardData_Load(gSave.language);
    CHECK(!scores() && !magical_hats());
    CardData_Free();
}
