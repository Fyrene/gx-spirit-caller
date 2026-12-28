#undef NDEBUG
#include <assert.h>
#include <stdio.h>
#include <string.h>
#include "links/func_ov002_0228fa1c.c"
LegacyEvents data_ov002_022ce288;
Ov002Duel data_ov002_022cf16c;
int data_ov002_022cd524;
static PcTrigger *current;
PcTrigger *pc_list_owner(void){return current;}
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
int Ov002_CountListableCards(int p,int card,int l){assert(card==0x140b);return (p+l)%3;}
void func_ov002_02259774(int p,int i,int v,int flag){
    assert(!v && flag==11 && !t.done);t.player=p;t.slot=i;t.done=1;
}
void func_ov002_02259834(void){assert(!t.done);t.done=2;}
int func_ov002_0228cdc0(int p,u32 m,int f){return f?func_ov002_0228cb48(p,m):-1;}
int func_ov002_0228d0ac(int p,u32 m,int f){return f?-1:func_ov002_0228cb48(p,m);}
int func_ov002_0228cf94(int p,u32 m){return func_ov002_0228cb48(p,m);}
int func_ov002_0228c584(int p,u32 m,int a,int b){return a==b?func_ov002_0228cb48(p,m):-1;}
int func_ov002_0228dbe4(int p,int i){return p+i;}
int func_ov002_0228de58(int p,int i){return p-i;}
int func_ov002_0228db8c(int p,int i){return (p+i)%3;}
/* SOURCES */
u16 Ov002_GetTargetSlot(PcTrigger *p,int i){assert(p==current-1);return target(p,i);}
static Trace run(int native,int p,int id,unsigned mask){
    t=(Trace){.mask=mask};data_ov002_022cd524=data_ov002_022cf16c.selectionPlayer=-1;
    (native?func_ov002_0228fa1c:original)(p,id,test);
    assert(data_ov002_022cd524==p && data_ov002_022cf16c.selectionPlayer==p);
    return t;
}
int main(void){
    int same=0,different=0;
    for(int id=0;id<8192;id++)for(int p=0;p<2;p++)for(int j=0;j<64;j++){
        current=&data_ov002_022ce288.entries[32+j%16];
        current->target_slots[2]=j&1;
        current[-1]=(PcTrigger){.side=1-p,.target_count=1,.target_slots={(j%5)<<8|p}};
        for(int s=0;s<2;s++)for(int i=0;i<11;i++){
            Ov002Slot *v=&data_ov002_022cf16c.players[s].slots[i];
            v->flags=((j+i)%4)<<22|((i+j)%7==6?4:0);v->card.id=100+j+i;
        }
        unsigned mask=j%16?j*2654435761u:0x7ff07ffu;
        Trace a=run(0,p,id,mask),b=run(1,p,id,mask);
        if(!memcmp(&a,&b,sizeof a))same++;
        else {
            assert(!(j%16) && (id==0x1768 || id==0x1928 || id==0x192a || id==0x1a9a));
            assert(a.done && a.player==p && b.done && b.player==1-p);different++;
        }
    }
    printf("slot routing %d equal %d side changes\n",same,different);
    assert(same+different==1048576 && different);
}
