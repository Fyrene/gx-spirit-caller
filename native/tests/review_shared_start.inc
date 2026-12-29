#undef NDEBUG
#include <assert.h>
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "resolve/func_ov002_021f5824.c"
struct Control gOv002_Chain;
_Alignas(int) char data_ov002_022d016c[0xd50],gOv002_Duel_DeckCount[0x870],gOv002_HandCounts[0x870];
struct Player gOv002_Duel[2];
int gOv002_PlayerTypes[2];
_Static_assert(sizeof(struct Player)==0x868,"player pitch");
typedef struct {struct Self record;int events[80],n,mask,selection,step;} Trace;
static Trace t;
static int env,side,desired,tribute;
static int log_event(int code,int a,int b,int c){
    int args[]={code,a,b,c};assert(t.n<=76);
    memcpy(t.events+t.n,args,sizeof args);t.n+=4;return 0;
}
static void check(void *p){assert(p==&t.record);}
_Noreturn void pc_missing_link(const char *s){(void)s;abort();}
int Ov002_CountFittingSlots(void *p){
    check(p);log_event(1,t.record.choice,0,0);return env>>(t.record.choice==2)&1;
}
int Ov002_CountTributableMonstersExcept(int p,int i){assert(p==side && i==-1);log_event(2,p,i,tribute);return tribute;}
int Ov002_CanActivateUnionEquipOrSummon(struct Func022059d8Self *p,int unused){
    (void)unused;check(p);log_event(3,0,0,0);return env&1;
}
int Ov002_CountActiveCards(int id){assert(id==0x13f2);return env>>1&1;}
int Ov002_SlotHasEffect(int p,int j,int id){assert(p==side && j==t.record.bits.index && id==0x15d3);return env>>1&1;}
int Ov002_GetTargetSlot(void *p,int i){assert(p && !i);return (env%10)<<8;}
int Ov002_HasSendableHandCost(int p,int a,int i,int b,int c){
    assert(p==side && a && i==t.record.field4 && !b && c);return env>>1&1;
}
int Ov002_FindFreeSpellZone(int p){assert(p==side);return (env&4)?5:-1;}
int Ov002_CanSpecialSummon(int p){assert(p==side);return env>>3&1;}
int Ov002_CountFreeMonsterZones(int p){assert(p==side);return env>>4&1;}
int Ov002_CountInGrave(int p,int id){assert(p==side);return env>>(id-0x167a)&1;}
int Ov002_CountActiveCardsOf(int p,int id,int i){assert(p!=side && id==0x178b && i==-1);return env>>1&1;}
int Ov002_CountFittingSlotsOf(void *p,int a){check(p);assert(a!=side);return (env&1) && (env&4);}
int Ov002_GetEffectOptionMessage(int id,int i){return id+i;}
int Ov002_AskFromFourOptions(int m,int a,int b,int c,int d,u32 flags){
    assert(a==t.record.id && b==a+1 && !c && !d && flags && flags<=3);
    t.mask=flags;SELECT=(flags&(1<<desired))?desired:1-desired;
    return log_event(4,m,a,flags);
}
void Ov002_RequestShowSelection(int p,int id,int s){assert(p!=side && id==t.record.id && s==SELECT);log_event(5,p,id,s);}
void Ov002_RequestTributeChoice(int p,unsigned short v,int n){log_event(6,p,v,n);}
int Ov002_StartPayLifePoints(struct Func021f49d0Self *p){check(p);return log_event(7,0,0,0);}
int Ov002_StartMarkOncePerTurn(struct F021f4a4c_Self *p,int unused){check(p);(void)unused;return log_event(8,0,0,0);}
int Ov002_GetEquippedSlot(int p,int i){log_event(9,p,i,0);return (env%10)<<8|(env&1);}
void Ov002_TributeOwnSlot(int p,int i){log_event(10,p,i,0);}
void Ov002_QueueAddSlotEffect(int p,int i,u16 id,int b,u16 c){assert(b==2 && !c);log_event(11,p,i,id);}
void Ov002_RequestSendHandAsCost(int p,int a,int b,int c){assert(c==1);log_event(12,p,a,b);}
/* ORIGINAL */
static Trace run(int native,int id,int ai,int prior){
    S021b8ecc prev={.field6=env%3};
    void *other=prior?&prev:NULL;
    t=(Trace){0};t.record.id=id;t.record.bits.player=side;t.record.bits.index=env%10;t.record.field4=env;
    STATE=0;SELECT=-1;MODE=env%3;
    COUNT(side)=env%4;COUNT(1-side)=env>>2&1;
    *(u32*)(gOv002_HandCounts+(1-side)*0x868)=env>>3&1;
    gOv002_PlayerTypes[side]=ai;
    struct Entry *e=&gOv002_Duel[env&1].slots[env%10];
    e->index=env&127;e->flag=env>>7&1;
    for(int phase=0;phase<=2;phase++){
        assert(STATE==phase);
        int r=native?pc_call_Ov002_StartChooseEffectAndPayCost((void*)&t.record,other):original(&t.record,other);
        log_event(13,r,STATE,t.record.choice);
        if(r==-1){assert(!phase);break;}
        assert(r==(phase==2) && (unsigned)SELECT<2);
        if(phase)assert(t.record.choice==SELECT+1);
    }
    t.selection=SELECT;t.step=STATE;return t;
}
int main(void){
    int ids[]={/* IDS */},total=0;
    for(unsigned i=0;i<sizeof ids/sizeof *ids;i++)for(side=0;side<2;side++)
    for(int ai=0;ai<2;ai++)for(desired=0;desired<2;desired++)for(env=0;env<512;env++)
    for(tribute=0;tribute<=(ids[i]==0x1581?5:0);tribute++)for(int prior=ids[i]==0x15f1;prior<2;prior++){
        Trace a=run(0,ids[i],ai,prior),b=run(1,ids[i],ai,prior);
        assert(!memcmp(&a,&b,sizeof a));total++;
    }
    assert(total==151552);
    printf("shared starts %d sequences\n",total);
}
