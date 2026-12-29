#undef NDEBUG
#include <assert.h>
#include <stdio.h>
#include <stdint.h>
#include <string.h>
#include "pc/commands/attack_direct.c"
#include "pc/commands/Ov002_CommandCycleHandHighlight.c"
PcCommandQueue gOv002_CommandQueue;
Ov002Battle gOv002_Battle;
Ov002Duel gOv002_Duel;
static int busy, mask;
typedef struct { int n, v[48]; } Trace;
static Trace trace;
static void record(int code,int a,int b,int c){
    int args[]={code,a,b,c};
    assert(trace.n<=44);
    memcpy(trace.v+trace.n,args,sizeof args);trace.n+=4;
}
int Ov002_GetSlotCardId(int p,int i){record(-1,p,i,0);return mask&(1<<i)?0x1a79:1;}
void Ov002_SetPlayerFlag(int p,int i,int v){record(-2,p,i,v);}
void Ov002_SetDuelFlag(int i,int v){record(-3,i,v,0);}
int Ov002_IsScreenCommandBusy(int n){record(-4,n,0,0);return busy;}
int Ov002_StartScreenCommand(int n,int a,int b,int c){record(n,a,b,c);return 1;}
unsigned long long _u32_div_f(unsigned a,unsigned b){return ((unsigned long long)(a%b)<<32)|(a/b);}
static PcCommandQueue q;
static Ov002Duel duel;
static Ov002Battle battle;
#undef gOv002_Duel
#define gOv002_Duel ((char *)&duel)
#define gOv002_HandCounts ((char *)&duel+12)
#define gOv002_Battle ((int *)&battle)
#define gOv002_CommandQueue (*(State *)&q)
#define Ov002_CommandAttackDirectly eur_attack
#define Ov002_CommandCycleHandHighlight eur_hand
/* EUR */
#undef gOv002_Duel
#undef gOv002_CommandQueue
#undef gOv002_Battle
#undef Ov002_CommandCycleHandHighlight
#undef Ov002_CommandAttackDirectly
int main(void){
    int n=0;
    for(int p=0;p<2;p++)
    for(int hand=0;hand<=128;hand++)
    for(int tick=-1;tick<=34;tick++){
        q.current.number=0x4567|(p<<15); q.active=1; q.next=tick;
        gOv002_CommandQueue=q;
        duel.players[p].handCount=gOv002_Duel.players[p].handCount=hand;
        trace=(Trace){0}; eur_hand(); Trace t=trace;
        trace=(Trace){0}; Ov002_CommandCycleHandHighlight();
        assert(!memcmp(&trace,&t,sizeof t)&&!memcmp(&q,&gOv002_CommandQueue,sizeof q));
        n++;
    }
    printf("%d hand pairs\n",n);
    n=0;
    for(int p=0;p<2;p++)
    for(int slot=0;slot<5;slot++)
    for(int id=0;id<512;id++)
    for(mask=0;mask<32;mask++)
    for(busy=0;busy<2;busy++)
    for(int next=0;next<=1;next++){
        q.current.number=0x4567|(p<<15);q.current.kind=slot;q.next=next;q.active=1;
        memset(&battle,0x55,sizeof battle);
        memset(&duel,0x44,sizeof duel);
        unsigned word=0x1337u|((id&1)<<13)|((unsigned)(id>>1)<<22);
        memcpy((char *)&duel+p*0x868+0x30+slot*20,&word,4);
        gOv002_CommandQueue=q; gOv002_Battle=battle; gOv002_Duel=duel;
        trace=(Trace){0}; eur_attack(); Trace t=trace;
        trace=(Trace){0}; Ov002_CommandAttackDirectly();
        assert(!memcmp(&trace,&t,sizeof t)&&!memcmp(&q,&gOv002_CommandQueue,sizeof q));
        assert(!memcmp(&duel,&gOv002_Duel,sizeof duel)&&!memcmp(&battle,&gOv002_Battle,sizeof battle));
        n++;
    }
    printf("%d attack pairs\n",n);
}
