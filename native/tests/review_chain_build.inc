#undef NDEBUG
#include <assert.h>
#include <string.h>
#include "chain.c"
static LegacyEvents q;
static PcTrigger *cards=&q.entries[32],*owner;
static u32 F;
static int scenario,first,offers,busy,gates;
static unsigned reject;
static int phase;
typedef struct {int n,args[100];} Calls;
static Calls calls;
static void event(int a,int b,int c,int d){
    int args[]={a,b,c,d};assert(calls.n<=96);
    memcpy(calls.args+calls.n,args,sizeof args);calls.n+=4;
}
PcTrigger *pc_swap_list_owner(PcTrigger *p){PcTrigger *old=owner;owner=p;return old;}
int Ov002_DecideDuelWinner(void){if(gates<10)gates=gates*10+1;return busy&1;}
int Ov002_RecheckBattlePositions(void){if(gates<10)gates=gates*10+2;return busy&2;}
void Ov002_SendLinkEvents(int x){event(1,x,0,0);}
int Ov002_ShouldShowChainActivation(PcTrigger *p){return p->id&1;}
int Ov002_ShouldHighlightChainCard(PcTrigger *p){return p->id&2;}
void Ov002_QueueCommand(u16 a,u16 b,u16 c,u16 d){event(a,b,c,d);}
void Ov002_QueueCardActivation(int a,int b,int c){event(2,a,b,c);}
int Card_IsMonster(int id){return id&1;}
unsigned Card_GetType(int id){return 0x16+(id&1);}
unsigned Card_GetIcon(int id){return id&7;}
int Card_TracksSpellActivation(int id){return id&1;}
int Ov002_GetSlotCardId(int p,int s){return gOv002_Duel.players[p].slots[s].card.id;}
int Ov002_SlotHasEffect(int p,int s,int i){return (p+s+i)&1;}
void Ov002_QueueAddSlotEffect(int a,int b,u16 c,int d,u16 e){event(100+d,a*16+b,c,e);}
int Ov002_HasStartEffectHandler(PcTrigger *p){return !(scenario&1) || p->id%2;}
int Ov002_HasChooseEffectHandler(PcTrigger *p){return !(scenario&2) || p->id%3;}
int Ov002_RecheckFieldEffects(void){if(gates<10)gates=gates*10+3;return busy&4;}
int Ov002_CanReplyToChainLink(PcTrigger *p){return p && (scenario&4);}
int Ov002_GetBattleCardIdBeforeAliases(Obj *o){return o->id;}
int Ov002_CheckPackedEffectActivation(u32 packed,u16 v,int n){event(3,packed,v,n);return 1;}
#include <setjmp.h>
static jmp_buf full;
static int overflow;
void Ov002_QueuePackedEffect(int mode,u32 packed,int index,u32 value){
    assert(mode==1);event(4,packed,index,value);
    if(q.secondary_count==16){overflow++;longjmp(full,1);}
    cards[q.secondary_count++]=(PcTrigger){.id=packed&8191,.index=index,.side=packed>>31};
}
static int dispatch(PcTrigger *p,PcTrigger *prev,int second){
    assert(owner==p && p==cards+q.depth && prev==(q.depth?p-1:NULL));
    event(5,p->id,prev?prev->id:-1,second);
    if(q.callback_step++<(scenario>>3&3))return 0;
    if(reject && second==phase && (reject>>(p->id-first)&1))return -1;
    return (p->id==first && (scenario&(32<<second)))?-1:1;
}
static int Ov002_StartEffect(PcTrigger *p,PcTrigger *v){return dispatch(p,v,0);}
static int Ov002_RunEffectChoice(PcTrigger *p,PcTrigger *v){return dispatch(p,v,1);}
static void Ov002_CopyDuelBytes(void *dst,void *src,int n){memcpy(dst,src,n);}
static int Ov002_RunChainReply(PcTrigger *p,int side){
    assert(p==cards+q.secondary_count-1 && q.depth==(int)q.secondary_count && q.depth<16);
    event(6,p->id,side,q.reactions.reserved);
    if(q.reactions.reserved++<(scenario>>7&3))return 0;
    q.reactions.result=offers++<(scenario>>9&3);
    if(q.reactions.result){
        int n=q.secondary_count++;cards[n]=(PcTrigger){.id=200+n,.side=side,.slot=6};
    }
    return 1;
}
#define D(off) (*(int*)((char*)&gOv002_Duel+0x1000+(off)))
/* ORIGINAL */
typedef struct {LegacyEvents state;Calls log;u32 flags;int owner,offers;} Snapshot;
static Snapshot snapshots[300];
static int run(int native,int n){
    q=(LegacyEvents){.secondary_count=n,.chain_active=1};q.reactions.count=1;
    owner=NULL;F=0x5aaa;offers=0;
    first=101;
    for(int i=0;i<n;i++)cards[i]=(PcTrigger){.id=first+i,.side=i%2,.slot=i%11,.index=2*i};
    PcChain chain={.flags=&F,.dispatch=dispatch,.highlight=Ov002_ShouldHighlightChainCard,.offer=Ov002_RunChainReply};
    for(int step=0;step<300;step++){
        calls=(Calls){0};
        assert((native?pc_build_chain(&q,&chain):Ov002_BuildChain())==1);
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
_Static_assert(sizeof(PcTrigger)==24 && offsetof(LegacyEvents,entries[32])==0x300 &&
    offsetof(LegacyEvents,secondary_count)==0x480 && offsetof(LegacyEvents,depth)==0x484 &&
    offsetof(LegacyEvents,pending)==0x488 && offsetof(LegacyEvents,chain_step)==0x59c &&
    offsetof(Ov002Duel,linked)==0x1d0c && offsetof(Ov002Duel,turnPlayer)==0x1cec &&
    offsetof(Ov002Duel,phase)==0x1cf8,"EUR chain aliases");

static void subsets(void){
    int sequences=0,steps=0;
    for(phase=0;phase<2;phase++)for(int n=1;n<=16;n++)for(unsigned mask=0;mask<(1u<<n);mask++){
        scenario=0;
        reject=mask;
        int ticks=run(0,n);
        assert(ticks==run(1,n));
        int left=0;
        for(int i=0;i<n;i++)if(!(mask>>i&1)){
            assert(cards[left].id==101+i && cards[left].index==2*i);
            left++;
        }
        assert(q.secondary_count==(unsigned)left && q.depth==left && !q.chain_active);
        assert(q.resolving==!!left && q.pending==left && !q.reactions.blocked);
        assert(q.reactions.running==!left && q.reactions.count==!left);
        assert(!overflow);
        steps+=ticks;
        sequences++;
    }
    reject=0;
    assert(sequences==262140 && steps==15531699);
    printf("build subsets %d sequences %d paired steps\n",sequences,steps);
}

static void waits(void){
    PcChain chain={.flags=&F};
    int cases=0;
    for(int n=1;n<=16;n++)for(int depth=0;depth<=n;depth++)
    for(int step=0;step<=7;step+=7)for(busy=0;busy<8;busy++){
        if(step && depth!=n)continue;
        LegacyEvents before={.secondary_count=n,.chain_active=1,.depth=depth,
                             .chain_step=step,.pending=depth,.reactions.blocked=!!step};
        LegacyEvents want=before;
        if(!step && !(busy&3)){
            want.reactions.blocked=1;
            want.depth=want.pending=0;
            want.chain_step=1;
        }
        if(step && !(busy&5))want.chain_step=n==1?11:8;
        for(int host=0;host<2;host++){
            q=before;calls=(Calls){0};gates=0;
            assert((host?pc_build_chain(&q,&chain):Ov002_BuildChain())==1);
            assert(!memcmp(&q,&want,sizeof q));
            assert(gates==(step?(busy&4?3:31):(busy&1?1:12)));
            assert(calls.n==(!step && !(busy&3)?4:0));
        }
        cases++;
    }
    busy=0;
    assert(cases==1344);
    printf("build waits %d paired states\n",cases);
}
static int boundary(int host){
    PcChain chain={.flags=&F,.offer=Ov002_RunChainReply};
    if(setjmp(full))return 1;
    assert((host?pc_build_chain(&q,&chain):Ov002_BuildChain())==1);
    return 0;
}
/* Each side can supply five field slots plus its saved participant.
 * Force successful eligibility. Stop both executions at the first
 * refused insertion, never continue on a fictitious success. */
static void limits(void){
    static Calls reference;
    static LegacyEvents saved;
    int pairs=0,stops=0;
    for(int count=1;count<=16;count++)for(int turn=0;turn<2;turn++)
    for(unsigned mask=0;mask<4096;mask++){
        memset(&gOv002_Duel,0,sizeof gOv002_Duel);
        memset(&gOv002_Battle,0,sizeof gOv002_Battle);
        gOv002_Duel.turnPlayer=turn;
        int want=0;
        for(int p=0;p<2;p++){
            gOv002_Battle.side[p]=p;gOv002_Battle.slot[p]=2;
            for(int j=0;j<6;j++)if(mask>>(6*p+j)&1){
                want++;
                if(j==5){
                    gOv002_Battle.cards[p].info=(struct Word){.id=0x1771,.flag=p,.value=6};
                }else{
                    Ov002Slot *v=&gOv002_Duel.players[p].slots[j];
                    v->card=(Ov002CardWord){.id=0x1771,.index=j+1,.player=p};v->active=1;
                }
            }
        }
        if(count==16)want=0;
        for(int host=0;host<2;host++){
            scenario=4;offers=0;F=0;
            q=(LegacyEvents){.secondary_count=count,.depth=count,.chain_step=11,.chain_active=1};
            cards[count-1].id=101;calls=(Calls){0};overflow=0;
            int stop=boundary(host);
            assert(stop==(count+want>16) && stop==overflow);
            assert(q.secondary_count==(unsigned)(stop?16:count+want));
            if(stop)assert(q.chain_step==11 && calls.n==8*(17-count));
            else if(want)assert(q.chain_step==1 && calls.n==8*want);
            else if(count==16)assert(q.resolving && !q.chain_active);
            else assert(q.chain_step==13 && offers==1);
            if(!host){saved=q;reference=calls;}
            else {
                assert(!memcmp(&saved,&q,sizeof q) && !memcmp(&reference,&calls,sizeof calls));
                pairs++;stops+=stop;
            }
        }
    }
    assert(pairs==131072 && stops==40962);
    printf("build automatic %d pairs, %d first refusals\n",pairs,stops);
}
int main(void){
    int total=0;
    assert(!gOv002_Duel.linked);
    for(scenario=0;scenario<2048;scenario++)for(int n=1;n<=16;n++){
        int steps=run(0,n);assert(steps==run(1,n));total+=steps;
    }
    waits();subsets();
    limits();
    printf("build %d paired steps\n",total);
}
