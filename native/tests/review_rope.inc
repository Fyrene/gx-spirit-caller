#undef NDEBUG
#include <assert.h>
#include <stdio.h>
#include <string.h>
#ifdef GX_LINKED_ROPE
#include "resolve/rope.h"
#include <stdlib.h>
_Noreturn void pc_bad_target(const char *field,unsigned value){
    fprintf(stderr,"%s %u\n",field,value);
    abort();
}
extern int pc_call_Ov002_StartRopeOfLife(PcTrigger *);
extern int pc_call_Ov002_ResolveRopeOfLife(PcTrigger *,PcTrigger *);
LegacyEvents gOv002_Chain;
Ov002Duel gOv002_Duel;
static Ov002CardWord list[ROPE_CAPACITY];
static int n,side,reads,hand,phase,resolved;
int Ov002_FindInGrave(int p,int id){
    assert(p==side && phase==3 && id==2*resolved+side);
    return resolved;
}
int Ov002_CanSpecialSummonFromGrave(int a,int b,int c){
    assert(a==side && b==side && c==resolved);
    return 1;
}
#else
#include <setjmp.h>
#include "resolve/Ov002_StartRopeOfLife.c"
#include "resolve/Ov002_ResolveRopeOfLife.c"
/* ORIGINAL */
_Alignas(int) char queue[0x600],players[0x1100];
struct Event events[32];
LegacyEvents gOv002_Chain;
Ov002Duel gOv002_Duel;
static struct Packed list[32];
static int n,side,reads,hand,phase,resolved,reads_per_key;
static jmp_buf stopped;
_Noreturn void pc_bad_target(const char *field,unsigned v){
    assert(!strcmp(field,"Rope of Life count") && v==(unsigned)n && v>8 && !reads);
    longjmp(stopped,1);
}
int Card_IsMonster(int id){return id>=100 && id<132;}
int Ov002_FindInGrave(int p,int id){assert(p==side);
    if(phase==3){assert(id==2*resolved+side);return resolved;}
    return id;}
int Ov002_CanSpecialSummonFromGrave(int a,int b,int c){assert(a==side && b==side && c<32);return 1;}
void Ov002_AddToCardList(int p,int k,int i){
    assert(p==side && k==14 && i==n && n<32);
    list[n].flag=p;list[n].value=i;n++;
}
#endif
void Ov002_BeginEventGroup(void){assert(phase==0 || phase==2);phase++;}
void Ov002_EndEventGroup(void){assert((phase==1 || phase==3) && !hand);phase++;}
void Ov002_DiscardHandCardAsCost(int s,int x){
    assert(hand && s==side && x==0);hand--;
    gOv002_Duel.players[side].handCount=hand;
}
int Ov002_ListCards(int p,int card,int arg){
    assert(phase==2 && !hand && p==side && card==0x14a7 && !arg);
#ifndef GX_LINKED_ROPE
    Ov002_ListCardsForRopeOfLife(p,0,0);
#endif
    return n;
}
int Ov002_GetCardListCount(void){return n;}
void *Ov002_GetListCard(int i){
#ifdef GX_LINKED_ROPE
    assert(i==reads && i<n);
#else
    assert(i==reads/reads_per_key && i<n);
#endif
    reads++;
    return list+i;
}
int check_Ov002_CanActivateSpecialSummonWithFreeZone(void *card,void *prev){
    assert(((PcTrigger*)card)->id==0x14a7 && !prev && phase==2);return 1;
}
int Ov002_CountFreeMonsterZones(int p){assert(p==side);return 1;}
void Ov002_StartSpecialSummonAskPosition(int p,void *card,int mode,int effect){
    assert(p==side && mode==1 && effect==(0x14a7<<16));
    assert(card==&gOv002_Duel.players[p].grave[resolved]);
    resolved++;
}
static void consume(PcTrigger *t){
    LegacyEvents *e=&gOv002_Chain;
    resolved=0;
    e->result=0x80;
    for(int i=0;i<n+3;i++){
        e->result=pc_call_Ov002_ResolveRopeOfLife(t,NULL);
        assert(e->result==(i<=n?0x7f:i==n+1?0x7e:0));
    }
    assert(resolved==n && e->target==n && phase==4);
}
#ifdef GX_LINKED_ROPE
int main(void){
    int cases=0;
    for(side=0;side<2;side++)for(int cards=0;cards<=8;cards++)
    for(n=0;n<=ROPE_CAPACITY;n++){
        PcTrigger t;
        memset(&t,0xcd,sizeof t);
        t.id=0x14a7;
        t.side=side;
        for(int i=0;i<n;i++)list[i]=(Ov002CardWord){.id=100+i,.index=i,.player=side};
        gOv002_Chain.first_result=phase=reads=0;
        hand=gOv002_Duel.players[side].handCount=cards;
        for(int i=0;i<cards+3;i++)
            assert(pc_call_Ov002_StartRopeOfLife(&t)==(i==cards+2));
        assert(t.target_base==n && reads==n && phase==2);
        for(int i=0;i<ROPE_CAPACITY;i++){
            u16 key;
            memcpy(&key,(unsigned char *)&t+8+2*i,2);
            assert(key==(i<n?2*i+side:0xcdcd));
        }
        consume(&t);
        cases++;
    }
    assert(cases==162);
    printf("Rope %d linked producer and consumer pairs\n",cases);
}
#else
static struct Wide obj;
static int run(int port,int count,int cards){
    memset(&obj,0xcd,sizeof obj);
    obj.flags.side=side;obj.card=0x14a7;
    gOv002_Chain.first_result=0;phase=n=reads=0;
    hand=cards;gOv002_Duel.players[side].handCount=cards;
    *(unsigned*)(queue+0x5d4)=count;
    reads_per_key=port?1:2;
    static PcTrigger t;
    memcpy(&t,&obj,sizeof t);
    if(setjmp(stopped)){
        assert(!memcmp(&t,&obj,sizeof t));
        return -1;
    }
    for(int i=0;i<cards+3;i++){
        int r=port?pc_call_Ov002_StartRopeOfLife(&t):original(&obj);
        assert(r==(i==cards+2));
    }
    if(port){
        consume(&t);
        memcpy(&obj,&t,sizeof t);
    }
    assert(n==count && obj.f6.count==n && reads==(port?n:2*n));
    for(int i=0;i<n;i++) assert(obj.entries[i]==2*i+side);
    return 1;
}
int main(void){
    int same=0,stops=0;
#ifdef DEFINED_ONLY
    const int limit=8;
#else
    const int limit=32;
#endif
    for(side=0;side<2;side++){
        for(unsigned i=0;i<32;i++){
            queue[0x5dc+i]=0x16;
            events[i]=(struct Event){.id=i,.pad=64,.flag16=1,.kind=14};
            ((struct Card*)(players+side*0x868+0x418))[i].id=100+i;
        }
        for(int cards=0;cards<=8;cards++)for(int count=0;count<=limit;count++){
            assert(run(0,count,cards)==1);
            struct Wide ref=obj;
            int r=run(1,count,cards);
            if(count<=8){assert(r==1 && !memcmp(&obj,&ref,sizeof obj));same++;}
            else {assert(r==-1 && ref.entries[8]==16+side && obj.entries[8]==0xcdcd);stops++;}
        }
    }
    assert(same==162 && stops==18*(limit-8));
    printf("Rope %d equal %d capacity stops\n",same,stops);
}
#endif
