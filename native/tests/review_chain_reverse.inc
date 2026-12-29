#undef NDEBUG
#include <assert.h>
#include <stdio.h>
#include <string.h>
#include "resolve_chain.c"
static PcTrigger *bound;
static LegacyEvents q;
static PcTrigger *cards=&q.entries[32];
static Ov002Duel *duel=&gOv002_Duel;
static int scenario,pass;
typedef struct {int n,v[256];} Log;
static Log logbook;
static void event(int a,int b,int c,int d){
    assert(logbook.n<=252);int args[]={a,b,c,d};
    memcpy(logbook.v+logbook.n,args,sizeof args);logbook.n+=4;
}
PcTrigger *pc_swap_list_owner(PcTrigger *p){PcTrigger *old=bound;bound=p;return old;}
int Ov002_IsRemoteEffect(struct Ov002Self2 *p){assert(p && !duel->linked);return 0;}
int Ov002_DecideDuelWinner(void){event(1,0,0,0);return 0;}
int Ov002_RecheckFieldEffects(void){return 0;}
void Ov002_QueueCommand(u16 a,u16 b,u16 c,u16 d){event(a,b,c,d);}
void Ov002_QueueWait(int n){event(2,n,0,0);}
int Ov002_IsCardEffectNegated(struct Self *p){assert(p);return scenario&1;}
void Ov002_DisableSlotCopyAndShowNegation(int a,int b,int c){event(3,a,b,c);}
void Ov002_RecordSpellTrapActivation(PcTrigger *p,int n){assert(p==bound);event(4,p->id,n,0);}
int Ov002_CanResolveLink(struct Card *p){assert((void*)p==bound);return !((scenario&2) && (bound->id&1));}
void Ov002_RefreshMovedTargetSlot(struct Node *p,int n){assert((void*)p==&cards[q.depth]);event(5,n,q.depth,0);}
int pc_resolve_effect(PcTrigger *p,PcTrigger *prev){
    assert(p==bound && p==cards+q.depth && prev==(q.depth?p-1:NULL));
    event(6,p->id,prev?prev->id:-1,q.result);
    if(prev && scenario&4)prev->flag1=1;
    return q.result>128-(scenario>>3&3)?q.result-1:0;
}
int Card_IsMonster(int id){return id&1;}
unsigned Card_GetIcon(int id){(void)id;return 0;}
int Ov002_GetSlotCardId(int p,int i){assert((unsigned)i<=10);return FIELD(p,i)->card.id;}
int Ov002_CountActiveCards(int i){(void)i;return 0;}
int Ov002_CountActiveCardsOf(int p,int i,int e){(void)p;(void)i;(void)e;return 0;}
int Ov002_SlotHasEffect(int p,int s,int i){(void)p;(void)s;(void)i;return 0;}
void Ov002_ApplyRoyalWritOfTaxation(int i){event(7,i,0,0);}
unsigned short Ov002_GetTargetSlot(struct node *p,int i){assert(p);return (scenario&16)?(i<<8):((i+5)<<8);}
int Ov002_IsTargetStillThere(PcTrigger *p,int j,int *out){assert(p==cards+q.depth && *out==(j<<8));return 1;}
void Ov002_QueueRemoveSlotEffect(int a,int b,int c,int d){event(100+d,a,b,c);}
_Static_assert(offsetof(LegacyEvents,secondary_count)==48*24,"next halfword");
static u16 successor(PcTrigger *r){
    u16 id;
    memcpy(&id,(char*)&q+((r-q.entries)+1)*24,2);
    if(r==cards+15)assert(id==16);
    return id;
}
static void known_bits(void){
    for(int i=0;i<256;i++)for(unsigned j=0;j<65536;j+=257){
        Ov002CardRecord r={.unk2=0xa55a};
        u16 bits=j;
        memcpy(&r,&bits,2);
        r.known=1;
        memcpy(&bits,&r,2);
        assert(bits==(j|0x8000) && r.unk2==0xa55a);
    }
}
int pc_target_fits(PcTrigger *p,int a,int b){event(8,p->id,a,b);return 1;}
unsigned Card_GetType(int id){(void)id;return 0x17;}
int Ov002_GetSlotType(int a,int b){(void)a;(void)b;return 1;}
int Ov002_SlotHasEffectValue(int a,int b,int c,int d){(void)a;(void)b;(void)c;(void)d;return 0;}
int Ov002_ShouldSendToGraveAfterChain(unsigned short *p){(void)p;return 0;}
void Ov002_QueueCardActivation(int a,int b,int c){event(9,a,b,c);}
u32 pc_move_trigger_slots(PcTrigger *p,u32 mask,int a,int b){
    assert(p->id==0x1534 && p->mode==1 && a==14 && b==10);
    event(10,p->side,p->slot,mask);return mask;
}
/* ORIGINAL */
typedef struct {LegacyEvents state;Log log;int owner;unsigned short known[16];} Snapshot;
static Snapshot ref[300];
static int run(int native,int n){
    q=(LegacyEvents){.secondary_count=n,.pending=n,.depth=n,.resolving=1};
    memset(duel,0,sizeof *duel);bound=NULL;
    for(int i=0;i<n;i++)cards[i]=(PcTrigger){.id=100+i,.side=(i^scenario)&1,.slot=i%10,.copy=i,.mode=(scenario&16)?0:2,.target_count=scenario>>5&3,.flag1=scenario>>7,.flag5=scenario&1};
    if(scenario&16)for(int j=0;j<3;j++){FIELD(0,j)->card.id=0x1534;FIELD(0,j)->active=1;}
    PcChain chain={0};
    for(pass=0;pass<300;pass++){
        logbook=(Log){0};
        assert((native?pc_resolve_chain(&q,&chain):Ov002_ResolveChain())==1);
        Snapshot *s=ref+pass;
        if(!native)*s=(Snapshot){q,logbook,bound?bound-cards:-1,{0}};
        else{
            assert(chain.owner==bound && s->owner==(bound?bound-cards:-1));
            assert(!memcmp(&s->state,&q,sizeof q) && !memcmp(&s->log,&logbook,sizeof logbook));
        }
        for(int i=0;i<16;i++){
            if(!native)s->known[i]=duel->records[i].known;
            else assert(s->known[i]==duel->records[i].known);
        }
        if(!q.resolving)return pass+1;
    }
    assert(0);
}
int main(void){
    known_bits();int total=0;
    for(scenario=0;scenario<256;scenario++)for(int n=1;n<=16;n++){
        int steps=run(0,n);assert(steps==run(1,n));total+=steps;
    }
    assert(total==322304);printf("reverse %d steps\n",total);
}
