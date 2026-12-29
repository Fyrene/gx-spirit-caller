#undef NDEBUG
#include <assert.h>
#include <stdio.h>
#include <string.h>
#include <stddef.h>
#include "chain.h"
#include "card_list.h"
LegacyEvents gOv002_Chain;
PcListState gOv002_CardList;
static int list[4],result,mask,chosen;
static void *owner;
typedef struct {int n,v[32];} Trace;
static Trace trace;
static int record(int a,int b,int c,int d,int e){
    int args[]={a,b,c,d,e};
    assert(trace.n<=27);memcpy(trace.v+trace.n,args,sizeof args);trace.n+=5;
    return mask&(1<<(a-1));
}
static int Ov002_CountFreeMonsterZones(int p){return record(1,p,0,0,0);}
static int Ov002_CanSpecialSummon(int p){return record(2,p,0,0,0);}
static int Ov002_LacksPlayerEffect1A1B(int p){return record(3,p,0,0,0);}
static int Ov002_ListCards(int p,int id,int a){return record(4,p,id,a,0);}
static int Ov002_GetCardListArgument(void *p){assert(p==owner);record(5,0,0,0,0);return -7;}
static void Ov002_ShowPrompt(int p,int a){record(6,p,a,0,0);}
static void Ov002_OpenCardList(int p,int n,int id,int a){record(7,p,n,id,a);}
int *Ov002_GetChosenListCard(void){record(8,0,0,0,0);return &chosen;}
static void Ov002_StartSpecialSummonAskPosition(int p,void *v,int n,int a){assert(v==&chosen);record(9,p,n,a,0);}
static void Ov002_StartSpecialSummon(int p,void *v,int n,int a,u32 b){assert(v==&chosen);record(10,p,n,a,b);}
static void Ov002_RequestShowOtherDeck(int p){record(11,p,0,0,0);}
static void Ov002_QueueDeckShuffle(int p){record(12,p,0,0,0);}
/* SOURCES */
_Static_assert(offsetof(LegacyEvents,reactions.count)==0x5d4 && offsetof(LegacyEvents,result)==0x5a8,"state");
int main(void){
    int n=0;
    for(int kind=0;kind<64;kind++)
    for(int v=0;v<=511;v++)
    for(int i=0;i<=32;i++){
        PcTrigger t={.kind=kind,.value=0xdead0000u|v};
        bank.count=i;
        for(int j=0;j<i;j++){
            bank.kinds[j]=j==i-1?kind:kind^1;
            bank.values[j]=0x12340000u|(v^(i&1));
        }
        memcpy((char *)&gOv002_Chain+0x5d4,(char *)&bank+0x5d4,sizeof bank-0x5d4);
        assert(eur_check((struct Card *)&t)==Ov002_IsTriggerEventMissing(&t));n++;
    }
    printf("%d reaction pairs\n",n);
    n=0;
    int stages[]={128,127,126,124,123,120,100};
    for(int id=0;id<8192;id++)
    for(int loc=0;loc<8;loc++)
    for(int k=0;k<7;k++)
    for(mask=0;mask<(k?1:16);mask++){
        PcTrigger a={.id=id,.side=loc&1,.flag14=(loc>>1)&1,.copy_bits=(loc&4)|1};
        PcTrigger b=a;
        result=gOv002_Chain.result=stages[k];
        memset(list,0x33,sizeof list);memcpy(&gOv002_CardList,list,sizeof list);
        owner=&a;trace=(Trace){0};int r=eur_summon((Card *)&a);
        Trace e=trace;owner=&b;trace=(Trace){0};
        assert(Ov002_ResolveSummonDeckChoiceByPosition(&b)==r && !memcmp(&trace,&e,sizeof e));
        assert(!memcmp(&a,&b,sizeof a) && !memcmp(list,&gOv002_CardList,sizeof list));n++;
    }
    printf("%d summon pairs\n",n);
}
