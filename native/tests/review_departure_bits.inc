#undef NDEBUG
#include <assert.h>
#include <stdio.h>
#include <string.h>
#include "pc/resolve/Ov002_ResolveMagicalHats.c"
#include "pc/trial/Ov002_QueueSendDeckTop.c"
struct Slot {u16 side:1,kind:4,number:9,state:2;};
struct Global data_ov002_022ce288;
Ov002Duel data_ov002_022cf16c;
static u32 seed;
static int scenario,choice[3],pos;
typedef struct {int n;u32 v[128][5];} Trace;
static Trace trace;
static void record(int op,int a,int b,int c,u32 d){
    u32 args[]={op,a,b,c,d};
    assert(trace.n<128);memcpy(trace.v[trace.n++],args,sizeof args);
}
void func_ov002_021ae400(int p,int m){record(1,p,m,0,0);}
void Ov002_OpenCardList(int p,int m,int id,int f){record(2,p,m,id,f);}
int *Ov002_GetChosenListCard(void){return &choice[pos];}
void func_ov002_021afffc(s32 i){assert(i==1||i==2);pos=i;record(3,i,0,0,0);}
int Ov002_CountActiveCards(int id){assert(id==0x135d);return scenario&1;}
int Ov002_FindFreeMonsterZone(int p){record(4,p,0,0,0);return data_ov002_022ce288.count+1;}
void Ov002_QueueAddSlotEffect(int a,int b,u16 c,int d,u16 e){assert(!e);record(5,a,b,c,d);}
int Ov002_TryChangePosition(PcTrigger *s,int p,int i,int a,int b){
    assert(s && !a && !b);record(6,p,i,0,0);return 1;
}
void func_ov002_021d6c98(struct Ov002Self *s,int p,int i){assert(s);record(7,p,i,0,0);}
void func_ov002_021d8840(unsigned p,unsigned m){record(8,p,m,0,0);}
void Ov002_QueueDeckShuffle(int p){record(9,p,0,0,0);}
void Ov002_QueueWait(int t){record(10,t,0,0,0);}
void func_ov002_021e2b3c(void){record(11,0,0,0,0);}
void func_ov002_021e2c5c(void){record(12,0,0,0,0);}
int func_ov002_02202030(struct Self *s,int a){assert(s);record(13,a,0,0,0);return !(scenario&32);}
u16 Ov002_GetTargetSlot(struct node *s,int i){assert(s&&!i);return 0;}
int Ov002_IsTargetStillThere(PcTrigger *s,int i,int *p){assert(s&&!i&&!p);return !(scenario&64);}
void func_ov002_02244fe4(int a,u32 b){record(14,a,0,0,b);}
int Ov002_ListCards(int a,int b,int c){record(15,a,b,c,0);return scenario&128?1:2;}
void func_ov002_0226b054(int p){record(16,p,0,0,0);}
void func_ov002_0227ac64(int p,struct Record *q,int a,int b,u32 e){
    assert(!e && (void *)q==&choice[pos]);record(17,p,pos,a,b);
}
unsigned Card_GetType(int id){return id&1?9:0;}
int Ov002_IsCardActiveAt(int p,int i,int id){assert(id==0x1a8d);return (scenario>>(p+i))&1;}
int Ov002_GetRemoveInsteadMask(void){return scenario&2;}
int Ov002_GoesToGrave(int n){return (n^scenario)&1;}
void Ov002_QueueCommand(u16 a,u16 b,u16 c,u16 d){record(18,a,b,c,d);}
void Ov002_QueueCardActivation(int a,int b,int c){record(19,a,b,c,0);}
void Ov002_AddPlayerEffect(int a,int b,int c,int d){record(20,a,b,c,d);}
void Ov002_QueueSetSlotFlag(int a,int b,int c,int d){record(21,a,b,c,d);}
int func_ov002_021e30b4(int a,int b,int c){record(22,a,b,0,c);return 1;}
/* SOURCES */
static int compare(Trace t,u32 high){
    assert(trace.n==t.n);int diff=0;
    for(int i=0;i<t.n;i++){
        if(t.v[i][0]==14||t.v[i][0]==22){
            assert((t.v[i][4]^trace.v[i][4])==(seed&high));
            diff+=t.v[i][4]!=trace.v[i][4];
            t.v[i][4]&=~high;
        }
    }
    assert(!memcmp(&t,&trace,sizeof t));
    return diff;
}
int main(void){
    int hd=0,dd=0,n=0;
    for(int j=0;j<3;j++)
    for(int p=0;p<2;p++)
    for(scenario=0;scenario<256;scenario++){
        seed=j==0?0:j==1?0xa5a50000u:~0u;
        Ov002Player *player=&data_ov002_022cf16c.players[p];
        for(int i=0;i<3;i++){
            player->slots[i].value=(scenario>>i)&1;
            player->slots[i].active=(scenario>>(i+1))&1;
            player->slots[i].card.index=i+1;
        }
        _Alignas(PcTrigger) struct Ov002Self a={.b0=p,.f0=123,.arr8={2<<5}},b=a;
        data_ov002_022ce288=(struct Global){.state=128};pos=0;
        for(int i=0;i<14 && data_ov002_022ce288.state;i++){
            struct Global start=data_ov002_022ce288;
            int old=pos;trace=(Trace){0};
            int r=eur_hats(&a,scenario&1);
            Trace t=trace;struct Global end=data_ov002_022ce288;
            data_ov002_022ce288=start;pos=old;trace=(Trace){0};
            assert(Ov002_ResolveMagicalHats(&b,scenario&1)==r);
            assert(!memcmp(&a,&b,sizeof a) && !memcmp(&end,&data_ov002_022ce288,sizeof end));
            hd+=compare(t,0xfffc0000u);n++;data_ov002_022ce288.state=r;
        }
        assert(!data_ov002_022ce288.state);
        int ids[]={0x14a5,0x16f9,0x106d,0x1653,0x1655,0x1185,0x12a2,0x1309,0x13e3,0x1687,0x16f5,0x17c5,0x19fe,1};
        player->deckCount=14;
        for(int i=0;i<14;i++)player->deck[i]=(Ov002CardWord){.id=ids[i],.index=i,.player=p};
        trace=(Trace){0};eur_deck(p,scenario%17,scenario&1,(scenario>>1)&1);
        Trace t=trace;trace=(Trace){0};Ov002_QueueSendDeckTop(p,scenario%17,scenario&1,(scenario>>1)&1);
        dd+=compare(t,0xffff0000u);
    }
    assert(hd && dd);
    printf("%d hats transitions, differing words hats %d deck %d\n",n,hd,dd);
}
