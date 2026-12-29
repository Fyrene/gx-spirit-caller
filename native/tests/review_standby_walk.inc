#undef NDEBUG
#include <assert.h>
#include <stdint.h>
#include "standby_phase.c"
#include "target_filter.c"
#include "chain.h"
static int scenario,wait_gate,checks,cancel,again;
static int gOv002_PlayerTypes[2];
static LegacyEvents queue;
#define d gOv002_Duel
typedef struct {int n,args[512]; char text[256];} Log;
static Log calls;
static int event(int k,int a,int b,int c){
    int args[]={k,a,b,c};assert(calls.n<=508);
    memcpy(calls.args+calls.n,args,sizeof args);calls.n+=4;return 0;
}
static int gate(int p,int n){
    event(1,p,n,d.scanIndex);
    if(n==wait_gate && !checks++){d.scanIndex=3;return 0;}
    return 1;
}
/* TABLE */
int Card_IsMonster(int id){return (id>=0x168c && id<=0x1692) || id==0x1358 || id==0x144a || id==0xff9 || id==0x14ac;}
int Ov002_GetSlotCardId(int p,int i){assert((unsigned)i<12);return d.players[p].slots[i].card.id;}
int Ov002_SlotHasCurrentTurnEffect(int p,int i,int id){event(2,p,i,id);return (scenario%17)==3;}
int Ov002_CountEffectiveLinksFromPlayer(int p,int i,int id,int other){event(3,p,i,id);return scenario>>other&1;}
int Ov002_GetSlotEffectValue(int a,int b,int c){return event(4,a,b,c);}
int Ov002_GetSlotCounterBelowLimit(int a,int b){event(5,a,b,0);return scenario%4;}
int Ov002_CanIncreaseSlotCounter(int a,int b){event(6,a,b,0);return 1;}
int Ov002_CountActiveCards(int i){event(7,i,0,0);return scenario&1;}
int Ov002_CountTributableMonstersExcept(int p,int i){event(8,p,i,0);return scenario%6;}
int Ov002_CountSpellCountersOf(int p){event(9,p,0,0);return scenario%5;}
int Ov002_SlotHasEffect(int a,int b,int c){event(10,a,b,c);return b==11 && (c==0x12c8 || c==0x1811);}
void Ov002_QueueIncrementOrResetSlotCounter(int a,int b,int c){event(11,a,b,c);}
void Ov002_QueueChangeCappedCounters(int a,int b,int c){event(12,a,b,c);}
int Ov002_DestroySlotByCardId(int a,int b,int c,int k){event(13,a,b,c);return event(14,k,0,0);}
void Ov002_TributeOwnSlot(int a,int b){event(15,a,b,0);}
void Ov002_QueueCardActivation(int a,int b,int c){event(16,a,b,c);}
void Ov002_QueueLoseLifePointsAsCost(int a,int b){event(17,a,b,0);}
int Ov002_QueueLoseLifePointsByEffect(int a,int b,int c,int k){event(18,a,b,c);return event(19,k,0,0);}
void Ov002_QueueHandShuffle(int a){event(20,a,0,0);}
void Ov002_UpdateCastleOfDarkIllusions(int a,int b,int c){event(21,a,b,c);}
void Ov002_UpdatePumpking(int a,int b){event(22,a,b,0);}
void Ov002_UpdateViserDes(int a,int b,int c){event(23,a,b,c);}
int Ov002_IsTargetPicked(void){event(24,0,0,0);return cancel++>=(scenario>>3&1);}
int Ov002_GetStandbyLifePointCost(int id){return (1+(id&3))*100;}
int Ov002_AiCompareBoards(int p){event(25,p,0,0);return scenario%3-1;}
void Ov002_QueueCommand(u16 k,u16 a,u16 b,u16 c){event(100+k,a,b,c);}
void Ov002_QueueShowCardEffect(int p,int id){event(26,p,id,0);}
void Ov002_ShowPrompt(int p,int id){event(27,p,id,0);}
void Ov002_BeginEventGroup(void){event(28,0,0,0);}
void Ov002_EndEventGroup(void){event(29,0,0,0);}
void Ov002_RecordEvent(int k,u32 v){event(30,k,v,0);}
u32 Ov002_FindCard(u32 v){event(31,v,0,0);return 0xf01;}
char *DialogText_Get(int n){return n==0xe8?"pay %s %d":n==0xe9?"tribute %s":"counter %s";}
char *Card_GetName(int id){static char s[32];snprintf(s,sizeof s,"card %d",id);return s;}
static void ask(const char *text){strcpy(calls.text,text);d.dialogResult=(scenario>>2)&1;}
static void request(TargetFilter f){
    Ov002_StartLocalSelection(7);
    d.selectionFilter=f==Ov002_FilterStandbyTribute?0x02267f40:0x02267f90;
}
static void Ov002_FormatText(char *out,const char *id,const char *name){
    pc_expand_text(out,DialogText_Get((uintptr_t)id),"%s",name);
}
static void Ov002_FormatDialogNumber(char *out,const char *s,int value){
    char num[16];snprintf(num,sizeof num,"%d",value);pc_expand_text(out,s,"%d",num);
}
#define P(n) (((struct Player*)&d)[(n)&1])
#define E(n,i) P(n).cards[i]
#define SELF P(player)
#define G (*(struct Global*)((char*)&d+0x1000))
#define gOv002_Duel_PlayerFlags ((char*)&d+0x11c)
#define gOv002_Duel_SlotFlags ((char*)&d+0x40)
#define gOv002_Duel_SlotActive ((char*)&d+0x38)
#define gOv002_Duel_PlayerEffectHead ((char*)&d+0x116)
#define gOv002_Duel_EffectNodes ((struct Node*)((char*)&d+0x14e4))
#define gOv002_Chain (*(struct Flags*)&queue)
#define gOv002_StandbyPhaseRepeatedSteps pc_standby_checks
#define gOv002_StandbyPhaseSteps pc_standby_effects
/* ORIGINAL */
static const StandbyActions actions={ask,pc_request_target_filter};
typedef struct {Ov002Duel duel;Log log;int pending,result;} Snapshot;
static Snapshot ref[80];
static int run(int native,int id,int player,int ai){
    memset(&d,0,sizeof d);queue.pending=0;checks=cancel=again=0;
    wait_gate=scenario%71;
    d.turnPlayer=player;d.selectedPlayer=1-player;d.selectedArea=1;d.selectedIndex=2;
    for(int p=0;p<2;p++){
        gOv002_PlayerTypes[p]=(ai>>p)&1;
        Ov002Player *r=&d.players[p];
        r->lifePoints=(int[]){99,100,200,401,6000,6001,8000}[scenario%7];
        int i=Card_IsMonster(id)?0:5;i+=scenario%5;
        r->slots[i].card.id=id;r->slots[i].active=1;r->slots[i].flags=scenario&0x46;
        r->slots[i].card.player=p;r->slots[i].card.index=scenario;
        r->slots[11].chain=1;r->slots[11].flags=(scenario%19==0)<<24;
    }
    for(int i=1;i<=2;i++){
        d.nodes[i].kind=1;d.nodes[i].unk2=(scenario>>1)&15;d.nodes[i].next=i==1?2:0;
        d.nodes[i].pair=i==1?0x12c8:0x1811;d.nodes[i].value=3+i;
    }
    for(int i=0;i<80;i++){
        calls=(Log){0};
        if(d.stepState==3 && !again++)queue.pending=1;
        int ret=native?pc_standby_phase(gOv002_PlayerTypes,&queue.pending,&actions):original();
        if(d.selectionFilter)assert(pc_target_filter(7,d.selectionFilter)==
            (id==0x161b?Ov002_FilterStandbySpellCounter:Ov002_FilterStandbyTribute));
        Snapshot *s=ref+i;
        if(!native)*s=(Snapshot){d,calls,queue.pending,ret};
        else {
            assert(!memcmp(&s->duel,&d,sizeof d) && !memcmp(&s->log,&calls,sizeof calls));
            assert(s->pending==queue.pending && s->result==ret);
        }
        if(ret)return i+1;
    }
    assert(0);
}
int main(void){
    int ids[]={0x1358,0x144a,0x134a,0x1360,0x1381,0x13f4,0x13f9,0x151a,0x1639,0x161b,
      0x168c,0x168d,0x168e,0x168f,0x1690,0x1691,0x1692,0x1afc,0xff9,0x14ac,
      0x130d,0x131a,0x180f,0x159c,0x15a0,0x1aa9,0x1a7e,0x15ee,0x17a1,0x187c,0x1000};
    int steps=0;
    for(scenario=0;scenario<213;scenario++)for(int player=0;player<2;player++)
    for(int ai=0;ai<4;ai++)for(unsigned i=0;i<sizeof ids/sizeof *ids;i++){
        int n=run(0,ids[i],player,ai);assert(n==run(1,ids[i],player,ai));steps+=n;
    }
    printf("standby %d paired steps\n",steps);
}
