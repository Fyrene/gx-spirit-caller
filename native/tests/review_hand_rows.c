#include "card_list_storage.h"
#include "game/ov002_card_tables.h"
#include "card.h"
#include "card_storage.h"
#include "game/scene2d.h"
#include <stdio.h>
#include <string.h>
#define CHECK(x) do { if (!(x)) { fprintf(stderr,"%d %s\n",__LINE__,#x); return 1; } } while (0)
#include "list_owner.h"
extern unsigned Card_GetType(int);
extern int Card_IsRoid(int), Card_IsMonster(int);
extern int func_ov002_021ca440(int,int),func_ov002_021c38c4(int,int);
extern int Ov002_CardHasAttribute(int,int),Ov002_GoesToGrave(int);
extern CardListFunction Ov002_ListCardsForARivalAppears,Ov002_ListCardsForBeastSoulSwap,
    Ov002_ListCardsForDestinyHeroDasher,Ov002_ListCardsForWonderGarage,func_ov002_0224db94;
static CardListFunction *const filters[]={
    Ov002_ListCardsForARivalAppears,Ov002_ListCardsForBeastSoulSwap,
    Ov002_ListCardsForDestinyHeroDasher,Ov002_ListCardsForWonderGarage,func_ov002_0224db94
};
_Static_assert(offsetof(LegacyEvents,reactions.value)==0x5fc,"reaction values");
_Static_assert(offsetof(LegacyEvents,reactions.kind)==0x5dc,"reaction codes");
_Static_assert(offsetof(LegacyEvents,reactions.count)==0x5d4,"reaction count");
_Static_assert(sizeof(Ov002Player)==0x868 && offsetof(Ov002Player,hand)==0x120,"hand");
static int run(const DuelCardTables *cards){
    PcTrigger owner={0};
    PcTrigger *saved=pc_swap_list_owner(&owner);
    PcReactions *q=&data_ov002_022ce288.reactions;
    int hits[5]={0},trials=0;
    for(int p=0;p<2;p++)for(int i=1;i<1460;i++){
        int id=cards->properties[i][0]&8191;
        if(!id)continue;
        int idx=i%80,copy=(i*17)%80,side=(i/80)&1,key=2*copy+side;
        Ov002Duel *d=&data_ov002_022cf16c;
        memset(d,0,sizeof *d);
        d->players[p].handCount=idx+1;
        d->players[p].hand[idx]=(Ov002CardWord){.id=id,.index=copy,.player=side};
        d->records[key].id=id;
        int monster=Card_IsMonster(id),ok=monster && func_ov002_021ca440(p,id);
        int level=monster?func_ov002_021c38c4(p,key):0;
        for(int variant=0;variant<5;variant++){
            memset(q,0,sizeof *q);
            int last=variant?31:1;
            q->count=last+1;
            q->value[last]=(key^(variant==2))|((p^(variant==3))<<9);
            q->kind[last]=variant==4?0x18:0x19;
            owner.target_slots[1]=0x1234;
            owner.target_slots[2]=level+(variant==1);
            owner.target_slots[3]=0x5678;
            PcTrigger before=owner;
            int expect[]={
                ok && variant!=1,ok && variant!=1 && Card_GetType(id)==11,
                ok && variant<2,ok && Card_IsRoid(id) && Card_GetType(id)==7 && level<=4,
                monster && Ov002_CardHasAttribute(id,1) && Ov002_GoesToGrave(key)
            };
            for(int j=0;j<5;j++){
                data_ov002_022cdc78.count=0;
                filters[j](p,0,idx);
                if(data_ov002_022cdc78.count!=expect[j])
                    fprintf(stderr,"id=%d side=%d variant=%d filter=%d expected=%d\n",id,p,variant,j,expect[j]);
                CHECK(data_ov002_022cdc78.count==expect[j]);
                CHECK(!memcmp(&before,&owner,sizeof owner) && pc_list_owner()==&owner);
                if(expect[j]){
                    CHECK(data_ov002_022cdc88[0].id==id && data_ov002_022ce088[0]==11);
                    hits[j]++;
                }
                trials++;
            }
        }
    }
    CHECK(pc_swap_list_owner(saved)==&owner);
    printf("%d checks, hits",trials);
    for(int j=0;j<5;j++){printf(" %d",hits[j]); CHECK(hits[j]>0 && hits[j]<trials/5);}
    puts("");
    return 0;
}
int main(int argc,char **argv){
    CHECK(argc==2 && card_open_eur(argv[1]));
    DuelCardTables cards={0};
    pc_bind_card_tables(&cards);
    gSave.language=3;
    CardData_Load(gSave.language);
    CHECK(!run(&cards));
    CardData_Free();
}
