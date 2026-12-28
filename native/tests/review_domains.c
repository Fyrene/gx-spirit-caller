#include "card_list_storage.h"
#include "game/ov002_card_tables.h"
#include "card.h"
#include "card_storage.h"
#include "game/scene2d.h"
#include <stdio.h>
#include <string.h>
#define CHECK(x) do { if (!(x)) { fprintf(stderr,"%d %s\n",__LINE__,#x); return 1; } } while (0)
#define FN(addr) func_ov002_##addr
extern CardListFunction FN(02249090),FN(0224a3d0),FN(0224b49c),FN(0224c69c),FN(0224e8fc),FN(02253390);
typedef struct { int key, target, area; CardListFunction *fn; } Test;
#define T(k,t,a,f) {k,t,a,FN(f)}
static const Test cases[]={
 T(0x1232,0x1117,13,02249090),T(0x12de,0xfc9,13,02249090),
 T(0x1476,0x1121,11,0224a3d0),T(0x15d0,0x15d1,11,0224a3d0),
 T(0x15d4,0x15d5,11,0224a3d0),T(0x165b,0x1645,11,0224a3d0),
 T(0x16fd,0x16fd,11,0224a3d0),T(0x17dd,0xff8,11,0224a3d0),
 T(0x1821,0x1820,11,0224a3d0),T(0x189a,0xfa7,11,0224a3d0),
 T(0x1507,0x1508,12,0224b49c),T(0x1508,0x1507,12,0224b49c),
 T(0x1610,0x1377,13,0224c69c),T(0x1611,0xfc9,13,0224c69c),
 T(0x167d,0x167c,13,0224c69c),T(0x1713,0x16f8,13,0224c69c),
 T(0x195c,0x1951,13,0224c69c),T(0x19b1,0x19a9,13,0224c69c),
 T(0x183d,0x1782,14,0224e8fc),T(0x1a42,0xfe4,14,0224e8fc)
};
static int run(void){
    int trials=0;
    for(unsigned i=0;i<sizeof cases/sizeof *cases;i++){
        const Test *t=cases+i;
        int idx=func_ov002_02253638(t->key);
        CHECK(idx>=0 && data_ov002_022cad34[idx].function==t->fn);
        for(int p=0;p<2;p++)for(int yes=0;yes<2;yes++){
            Ov002Duel *d=&data_ov002_022cf16c;
            memset(d,0,sizeof *d);
            Ov002Player *r=&d->players[p];
            Ov002CardWord *areas[]={r->hand,r->extra,r->deck,r->grave};
            u32 *counts[]={&r->handCount,&r->extraCount,&r->deckCount,&r->graveCount};
            *counts[t->area-11]=2;
            Ov002CardWord *row=areas[t->area-11];
            row[0].id=4507;
            row[1]=(Ov002CardWord){.id=yes?t->target:5418,.player=p,.index=1};
            d->records[2+p].id=row[1].id;
            data_ov002_022cdc78.count=0;
            data_ov002_022cad34[idx].function(p,t->key,1);
            if(data_ov002_022cdc78.count!=yes)fprintf(stderr,"key %x p%d yes%d got%d\n",t->key,p,yes,data_ov002_022cdc78.count);
            CHECK(data_ov002_022cdc78.count==yes);
            if(yes)CHECK(data_ov002_022cdc88[0].id==t->target && data_ov002_022ce088[0]==t->area);
            trials++;
        }
    }
    CHECK(data_ov002_022cad34[390].function==FN(02253390));
    for(int p=0;p<2;p++)for(int kind=12;kind<=15;kind++){
        Ov002Player *r=&data_ov002_022cf16c.players[p];
        Ov002CardWord *areas[]={r->extra,r->deck,r->grave,r->removed};
        unsigned cap[]={30,80,110,110};
        u32 *counts[]={&r->extraCount,&r->deckCount,&r->graveCount,&r->removedCount};
        int j=kind-12;
        memset(r,0,sizeof *r);
        for(unsigned n=0;n<=cap[j];n++){
            *counts[j]=n;
            if(n)areas[j][n-1]=(Ov002CardWord){.id=4000+n,.index=n,.player=p};
            data_ov002_022cdc78.count=0;
            data_ov002_022cad34[390].function(p,65535,kind);
            CHECK((unsigned)data_ov002_022cdc78.count==n);
            CHECK(!memcmp(data_ov002_022cdc88,areas[j],4*n));
            for(unsigned k=0;k<n;k++)CHECK(data_ov002_022ce088[k]==kind);
            trials++;
        }
    }
    printf("%d list domain checks\n",trials);
    return 0;
}
#include "game/ov002_selection.h"
extern unsigned Card_GetType(int),Card_GetIcon(int);
extern int func_ov002_0226d9e4(int,int),func_ov002_0226df10(int,int);
extern int func_ov002_022663cc(void);
static int selectors(const DuelCardTables *cards) {
    Ov002Duel *d=&data_ov002_022cf16c;
    int spell=0;
    for(int i=1;i<1460 && !spell;i++){
        int id=cards->properties[i][0]&8191;
        if(Card_GetType(id)==22 && Card_GetIcon(id)==4) spell=id;
    }
    CHECK(spell && Card_GetType(0x1316)==23);
    for(int side=0;side<2;side++){
        Ov002Slot *slots=d->players[side].slots;
        const int picks[][3]={{0x19a3,0x1316,3},{0x19a4,spell,3},{0x19c8,0x1315,2}};
        for(int i=0;i<3;i++)for(int n=0;n<=4;n++){
            memset(d,0,sizeof *d);
            for(int j=0;j<n;j++){
                slots[5+j].card.id=picks[i][1];
                slots[5+j].active=1;
            }
            CHECK(func_ov002_0226d9e4(side,picks[i][0])==(n>=picks[i][2]));
            CHECK(data_ov002_022cd300.player==side && data_ov002_022cd300.card==picks[i][0]);
        }
        for(int k=0;k<4;k++)for(int i=0;i<4;i++){
            memset(d,0,sizeof *d);
            slots[0].card.id=0x18bf+i;
            slots[4].card.id=0x196b+k;
            slots[0].active=slots[4].active=1;
            CHECK(func_ov002_0226df10(side,0x196b+k)==(i==k));
        }
        memset(d,0,sizeof *d);
        d->turnPlayer=side;
        d->phase=7;
        CHECK(!func_ov002_022663cc() && d->lastTurnState==1 && d->savedPhase==7);
        CHECK(!func_ov002_022663cc() && d->lastTurnState==8);
    }
    puts("30 material thresholds, 32 paired IDs and two empty Last Turn starts");
    return 0;
}
int main(int argc,char **argv){
    CHECK(argc==2 && card_open_eur(argv[1]));
    DuelCardTables cards={0};
    pc_bind_card_tables(&cards);
    gSave.language=3;
    CardData_Load(gSave.language);
    CHECK(!run());
    CHECK(!selectors(&cards));
    CardData_Free();
}
