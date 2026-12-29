#undef NDEBUG
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "links/func_ov002_0228fa1c.c"
LegacyEvents gOv002_Chain;
Ov002Duel gOv002_Duel;
int gOv002_AiState;
static PcTrigger *current_owner;
/* OWNER */
#define current current_owner
typedef struct {unsigned id:13,rest:19;} CardBits;
u16 Ov002_GetTargetSlot(PcTrigger *p,int i);
typedef struct {unsigned mask,seen,rng;int player,slot,done;} Trace;
static Trace t;
unsigned Ov002_Random(unsigned n){assert(n);return (t.rng=t.rng*1664525u+1013904223u)%n;}
static int test(void *owner,int side,int i){
    assert(owner==current);
    unsigned bit=1u<<(16*side+i);assert(!(t.seen&bit));t.seen|=bit;
    return !!(t.mask&bit);
}
unsigned Card_GetLevel(int i){return i%13;}
int Card_IsFusion(int i){return i&1;}
int Ov002_GetSlotLevel(int p,int i){return (p+i)%7;}
int Ov002_CountListableCards(int p,int card,int l){assert(card==0x140b || card==0x1a98);return (p+l)%3;}
void Ov002_RecordSelectedAction(int p,int i,int v,int flag){
    assert(!v && flag==11 && !t.done);t.player=p;t.slot=i;t.done=1;
}
void Ov002_ClearSelectionAction(void){assert(!t.done);t.done=2;}
int Ov002_AiPickPriorityOrStrongSlot(int p,u32 m,int f){return f?Ov002_AiPickRandomSlot(p,m):-1;}
int Ov002_AiPickExpendableSlot(int p,u32 m,int f){return f?-1:Ov002_AiPickRandomSlot(p,m);}
int Ov002_AiPickWeakNonPrioritySlot(int p,u32 m){return Ov002_AiPickRandomSlot(p,m);}
int Ov002_AiPickMaskedMonsterByStats(int p,u32 m,int a,int b){return a==b?Ov002_AiPickRandomSlot(p,m):-1;}
int Ov002_AiFindLevelUpCard(int p,int i){return p+i;}
int Ov002_AiScoreByBaseAttack(int p,int i){return (p+i)%3;}
/* SOURCES */
u16 Ov002_GetTargetSlot(PcTrigger *p,int i){assert(p==current-1);return target(p,i);}
static Trace run(int native,int p,int id,unsigned mask){
    t=(Trace){.mask=mask};gOv002_AiState=gOv002_Duel.selectionPlayer=-1;
    (native?Ov002_AiPickFilteredEffectTarget:original)(p,id,test);
    assert(gOv002_AiState==p && gOv002_Duel.selectionPlayer==p);
    return t;
}
static PcTrigger *initial,*next_owner;
static int swap_at,visits;
static int rebind(void *owner,int side,int slot){
    /* All 22 callback invocations use the original mask argument. */
    assert(owner==initial && side*11+slot==visits);
    if(visits++==swap_at)assert(pc_swap_list_owner(next_owner)==initial);
    unsigned bit=1u<<(16*side+slot);
    t.seen|=bit;
    return !!(t.mask&bit);
}
static Trace change_owner(int native,int p,unsigned mask){
    t=(Trace){.mask=mask};visits=0;
    pc_swap_list_owner(initial);
    gOv002_AiState=gOv002_Duel.selectionPlayer=-1;
    (native?Ov002_AiPickFilteredEffectTarget:original)(p,0x1a98,rebind);
    assert(visits==22 && current==next_owner && t.seen==0x7ff07ffu);
    assert(gOv002_AiState==p && gOv002_Duel.selectionPlayer==p);
    return t;
}
static void changes(void){
    int n=0;
    for(int p=0;p<2;p++)for(int depth=0;depth<16;depth++)
    for(int flags=0;flags<4;flags++)for(swap_at=0;swap_at<22;swap_at++){
        initial=&gOv002_Chain.entries[32+depth];
        next_owner=&gOv002_Chain.entries[32+(depth+8)%16];
        initial->target_slots[2]=flags&1;
        next_owner->target_slots[2]=flags>>1;
        next_owner[-1]=(PcTrigger){.side=1-p,.target_count=1,.target_slots={(depth%5)<<1|p}};
        for(int k=0;k<4;k++){
            unsigned mask=(k&1?0x7ffu:0)|(k&2?0x7ff0000u:0);
            Trace a=change_owner(0,p,mask),b=change_owner(1,p,mask);
            assert(a.done==(flags>>1?2:!!mask));
            assert(!memcmp(&a,&b,sizeof a));n++;
        }
    }
    assert(n==11264);
    printf("slot owner changes %d equal\n",n);
}
int main(void){
    changes();
    int same=0;
    for(int packed=0;packed<2;packed++)for(int id=0;id<8192;id++)for(int p=0;p<2;p++)for(int j=0;j<64;j++){
        current=&gOv002_Chain.entries[32+j%16];
        current->target_slots[2]=j&1;
        current[-1]=(PcTrigger){.side=1-p,.target_count=1,.target_slots={(j%5)<<(packed?1:8)|p}};
        for(int s=0;s<2;s++)for(int i=0;i<11;i++){
            Ov002Slot *v=&gOv002_Duel.players[s].slots[i];
            v->flags=((j+i)%4)<<22|((i+j)%7==6?4:0);v->card.id=100+j+i;
        }
        unsigned mask=j%16?j*2654435761u:0x7ff07ffu;
        Trace a=run(0,p,id,mask),b=run(1,p,id,mask);
        assert(!memcmp(&a,&b,sizeof a));
        same++;
    }
    assert(same==2097152);
    printf("slot routing %d equal\n",same);
}
