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
extern CardListFunction Ov002_ListCardsForVampireGenesis,Ov002_ListCardsForDoubleAttack,
    Ov002_ListCardsForAncientGearFactory,Ov002_ListCardsForArmedChanger;
extern unsigned Card_GetLevel(int),Card_GetIcon(int);
extern int Card_IsAncientGear(int),Card_GetAttackOrUnknown(int),func_ov002_021c33e4(int,int,int);
static int paired(const DuelCardTables *cards){
    PcTrigger owner={.id=0x18cb,.slot=6};
    PcTrigger *saved=pc_swap_list_owner(&owner);
    int gear=0,low=0,high=0,equip=0;
    for(int i=1;i<1460;i++){
        int id=cards->properties[i][0]&8191;
        if(!Card_IsMonster(id)){
            if(Card_GetIcon(id)==3)equip=id;
            continue;
        }
        unsigned level=Card_GetLevel(id);
        if(Card_IsAncientGear(id) && level>4)gear=id;
        if(Card_GetType(id)==2){
            if(level<=3 && func_ov002_021ca440(0,id))low=id;
            if(level>=5)high=id;
        }
    }
    printf("gear %d zombies %d/%d equip %d\n",gear,low,high,equip);
    CHECK(gear && low && high && equip);
    int trials=0;
    for(int p=0;p<2;p++)for(int idx=0;idx<80;idx++)for(int v=0;v<2;v++){
        Ov002Duel *d=&data_ov002_022cf16c;
        memset(d,0,sizeof *d);
        Ov002Player *r=&d->players[p];
        owner.side=p;
        owner.target_slots[1]=0x1234;
        owner.target_slots[3]=0x5678;
        r->handCount=idx+1;
        r->graveCount=idx?3:2;
        int last=r->graveCount-1;
        r->hand[idx]=(Ov002CardWord){.id=high,.player=p,.index=idx};
        r->grave[0]=(Ov002CardWord){.id=high,.player=p,.index=80};
        r->grave[1]=(Ov002CardWord){.id=4507,.player=p,.index=81};
        r->grave[last]=(Ov002CardWord){.id=low,.player=p,.index=82};
        d->records[2*idx+p].id=high;
        CHECK(func_ov002_021c33e4(p,p,last));
        owner.target_slots[2]=v?Card_GetLevel(low):Card_GetLevel(high);
        data_ov002_022cdc78.count=0;
        Ov002_ListCardsForVampireGenesis(p,0,idx);
        CHECK(data_ov002_022cdc78.count==1-v);
        if(!v)CHECK(data_ov002_022cdc88[0].id==low && data_ov002_022ce088[0]==14);
        owner.target_slots[2]=0;
        data_ov002_022cdc78.count=0;
        Ov002_ListCardsForVampireGenesis(p,0,idx);
        CHECK(data_ov002_022cdc78.count==1 && data_ov002_022cdc88[0].id==high && data_ov002_022ce088[0]==11);
        r->slots[4].card.id=low;
        r->slots[4].active=v;
        data_ov002_022cdc78.count=0;
        Ov002_ListCardsForDoubleAttack(p,0,idx);
        CHECK(owner.target_slots[2]==Card_GetLevel(high));
        CHECK(owner.target_slots[1]==0x1234 && owner.target_slots[3]==0x5678);
        CHECK(data_ov002_022cdc78.count==v);
        if(v)CHECK(data_ov002_022cdc88[0].id==high && data_ov002_022ce088[0]==11);
        r->hand[idx].id=v?equip:high;
        data_ov002_022cdc78.count=0;
        Ov002_ListCardsForArmedChanger(p,0,idx);
        CHECK(data_ov002_022cdc78.count==v);
        if(v)CHECK(data_ov002_022cdc88[0].id==equip && data_ov002_022ce088[0]==11);
        unsigned limit=v?3000:1000;
        data_ov002_022cdc78.count=0;
        Ov002_ListCardsForArmedChanger(p,0,0x10000000|limit);
        int n=0;
        for(int j=0;j<=last;j++)if((unsigned)Card_GetAttackOrUnknown(r->grave[j].id)<=limit){
            CHECK(data_ov002_022cdc88[n].id==r->grave[j].id && data_ov002_022ce088[n]==14);
            n++;
        }
        CHECK(data_ov002_022cdc78.count==n);
        r->hand[idx].id=gear;
        d->records[2*idx+p].id=gear;
        r->grave[0].id=gear;
        r->grave[last].id=v?gear:low;
        data_ov002_022ce288.list_start=127;
        data_ov002_022cdc78.count=0;
        Ov002_ListCardsForAncientGearFactory(p,0,idx);
        CHECK(data_ov002_022cdc78.count==2*v);
        for(int j=0;j<2*v;j++)CHECK(data_ov002_022cdc88[j].id==gear && data_ov002_022ce088[j]==14);
        trials+=6;
    }
    CHECK(pc_swap_list_owner(saved)==&owner);
    printf("%d paired list checks\n",trials);
    return 0;
}
int main(int argc,char **argv){
    CHECK(argc==2 && card_open_eur(argv[1]));
    DuelCardTables cards={0};
    pc_bind_card_tables(&cards);
    gSave.language=3;
    CardData_Load(gSave.language);
    CHECK(!run(&cards));
    CHECK(!paired(&cards));
    CardData_Free();
}
