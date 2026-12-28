#undef NDEBUG
#include <assert.h>
#include <string.h>
#include "chain.c"
static LegacyEvents q;
static PcTrigger *cards=&q.entries[32],*owner;
static u32 F;
static int scenario,first,offers;
typedef struct {int n,args[64];} Calls;
static Calls calls;
static void event(int a,int b,int c,int d){
    int args[]={a,b,c,d};assert(calls.n<=60);
    memcpy(calls.args+calls.n,args,sizeof args);calls.n+=4;
}
PcTrigger *pc_swap_list_owner(PcTrigger *p){PcTrigger *old=owner;owner=p;return old;}
int func_ov002_021b04c8(void){return 0;}
int func_ov002_02254154(void){return 0;}
void func_ov002_02245100(int x){event(1,x,0,0);}
int func_ov002_021e35ac(PcTrigger *p){return p->id&1;}
int func_ov002_02257db4(PcTrigger *p){return p->id&2;}
void Ov002_QueueCommand(u16 a,u16 b,u16 c,u16 d){event(a,b,c,d);}
void Ov002_QueueCardActivation(int a,int b,int c){event(2,a,b,c);}
int Card_IsMonster(int id){return id&1;}
unsigned Card_GetType(int id){return 0x16+(id&1);}
unsigned Card_GetIcon(int id){return id&7;}
int func_02031208(int id){return id&1;}
int Ov002_GetSlotCardId(int p,int s){return data_ov002_022cf16c.players[p].slots[s].card.id;}
int Ov002_SlotHasEffect(int p,int s,int i){return (p+s+i)&1;}
void Ov002_QueueAddSlotEffect(int a,int b,u16 c,int d,u16 e){event(100+d,a*16+b,c,e);}
int func_ov002_02257c88(PcTrigger *p){return !(scenario&1) || p->id%2;}
int func_ov002_02257cdc(PcTrigger *p){return !(scenario&2) || p->id%3;}
int func_ov002_0225702c(void){return 0;}
int func_ov002_021e36b8(PcTrigger *p){return p && (scenario&4);}
int Ov002_GetBattleCardIdBeforeAliases(Obj *o){return o->id;}
int func_ov002_021fd81c(u32 packed,u16 v,int n){event(3,packed,v,n);return 1;}
static int overflow;
void func_ov002_021e2e80(int mode,u32 packed,int index,u32 value){
    assert(mode==1);event(4,packed,index,value);
    if(q.secondary_count==16){overflow++;return;}
    cards[q.secondary_count++]=(PcTrigger){.id=packed&8191,.index=index,.side=packed>>31};
}
static int dispatch(PcTrigger *p,PcTrigger *prev,int second){
    assert(owner==p && p==cards+q.depth && prev==(q.depth?p-1:NULL));
    event(5,p->id,prev?prev->id:-1,second);
    if(q.callback_step++<(scenario>>3&3))return 0;
    return (p->id==first && (scenario&(32<<second)))?-1:1;
}
static int func_ov002_02257c54(PcTrigger *p,PcTrigger *v){return dispatch(p,v,0);}
static int func_ov002_02257ca8(PcTrigger *p,PcTrigger *v){return dispatch(p,v,1);}
static void func_ov002_0229cd70(void *dst,void *src,int n){memcpy(dst,src,n);}
static int func_ov002_021e3968(PcTrigger *p,int side){
    assert(p==cards+q.secondary_count-1 && q.depth==(int)q.secondary_count && q.depth<16);
    event(6,p->id,side,q.reactions.reserved);
    if(q.reactions.reserved++<(scenario>>7&3))return 0;
    q.reactions.result=offers++<(scenario>>9&3);
    if(q.reactions.result){
        int n=q.secondary_count++;cards[n]=(PcTrigger){.id=200+n,.side=side,.slot=6};
    }
    return 1;
}
#define D(off) (*(int*)((char*)&data_ov002_022cf16c+0x1000+(off)))
/* ORIGINAL */
typedef struct {LegacyEvents state;Calls log;u32 flags;int owner,offers;} Snapshot;
static Snapshot snapshots[300];
static int run(int native,int n){
    q=(LegacyEvents){.secondary_count=n,.chain_active=1};q.reactions.count=1;
    owner=NULL;F=0x5aaa;offers=0;
    first=101;
    for(int i=0;i<n;i++)cards[i]=(PcTrigger){.id=first+i,.side=i%2,.slot=i%11,.index=2*i};
    PcChain chain={.flags=&F,.dispatch=dispatch,.highlight=func_ov002_02257db4,.offer=func_ov002_021e3968};
    for(int step=0;step<300;step++){
        calls=(Calls){0};
        assert((native?pc_build_chain(&q,&chain):func_ov002_021e3dac())==1);
        Snapshot *s=snapshots+step;
        if(!native)*s=(Snapshot){q,calls,F,owner?owner-cards:-1,offers};
        else {
            assert(owner==chain.owner && s->owner==(owner?owner-cards:-1));
            assert(s->offers==offers && s->flags==F && !memcmp(&s->state,&q,sizeof q));
            assert(!memcmp(&s->log,&calls,sizeof calls));
        }
        if(!q.chain_active)return step+1;
    }
    assert(0);
}
int main(void){
    int total=0;
    assert(!data_ov002_022cf16c.linked);
    for(scenario=0;scenario<2048;scenario++)for(int n=1;n<=16;n++){
        int steps=run(0,n);assert(steps==run(1,n));total+=steps;
    }
    scenario=4;
    for(int i=0;i<2;i++){
        data_ov002_022cf16c.players[i].slots[0].card.id=0x1771;
        data_ov002_022cf16c.players[i].slots[0].active=1;
    }
    for(int native=0;native<2;native++){
        q=(LegacyEvents){.secondary_count=15,.depth=15,.chain_step=11};
        cards[14].id=101;calls=(Calls){0};overflow=0;
        PcChain chain={.flags=&F};
        assert((native?pc_build_chain(&q,&chain):func_ov002_021e3dac())==1);
        assert(q.secondary_count==16 && overflow==1);
    }
    printf("build %d paired steps, both attempt a seventeenth append under forced acceptance\n",total);
}
