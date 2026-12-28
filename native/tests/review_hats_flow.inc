#undef NDEBUG
#include <assert.h>
#include <stdio.h>
#include <string.h>
#include "card.h"
#include "card_assets.h"
#include "records.h"
#include "links/dispatch.h"
#include "duel_commands.h"
#include "command_queue.h"
#include "card_action.h"
#define D data_ov002_022cf16c
#define E data_ov002_022ce288
#define R E.reactions
#define Q data_ov002_022ce950
extern PcCommandQueue Q;
#include "card_list_storage.h"
#include "links/trigger_actions.h"
#include "game/ov002_selection.h"
#define S data_ov002_022cd300
#define L data_ov002_022cdc78
extern int data_ov002_022cd744[];
extern int func_ov002_02279b84(void);
extern void Ov002_DispatchCommand(void);
void func_ov002_021ae400(int p,int msg){assert(p>=0 && msg>0);}
int func_ov002_0229ade0(int cmd,int a,int b,int c){
    (void)a;(void)b;(void)c;assert(cmd>0);return 1;
}
static void drain(void){
    for(unsigned i=0;i<Q.count;i++){
        Q.current=Q.entries[i]; Q.active=1; Q.next=0;
        for(int j=0;j<90 && Q.active;j++)Ov002_DispatchCommand();
        assert(!Q.active);
    }
    Q.count=0;
}
static Ov002CardWord word(int side,int i,int id){
    D.records[2*i+side].id=id;
    return (Ov002CardWord){.id=id,.index=i,.player=side};
}
#include "menu/menu.h"
extern int func_ov002_021afaf0(void),func_ov002_021afbc4(void),func_ov002_021aff78(int);
#define func_ov002_0229f788(m) ((void)(m))
#define func_ov002_022a10fc(m,i) ((void)(m),(void)(i))
/* MENU */
#undef func_ov002_0229f788
#undef func_ov002_022a10fc
unsigned residue;
extern int pc_call_eur_hats(PcTrigger *,PcTrigger *);
static int pass,frames,limit;
static struct Frame {
    Ov002Duel duel;
    PcTrigger trigger;
    PcCommandQueue queue;
    LegacyEvents events;
    Ov002Selection selection;
    PcListState list;
    Ov002CardWord cards[3];
    u16 ranks[3];
} trace[96];
static void check(PcTrigger *t){
    assert(frames<96);
    struct Frame *f=&trace[frames++];
    if(!pass){
        f->duel=D; f->trigger=*t; f->queue=Q; f->events=E; f->selection=S; f->list=L;
        memcpy(f->cards,data_ov002_022cdc88,sizeof f->cards);
        memcpy(f->ranks,data_ov002_022ce088,sizeof f->ranks);
        return;
    }
    assert(frames<=limit);
    assert(!memcmp(&f->duel,&D,sizeof D));
    assert(!memcmp(&f->trigger,t,sizeof *t));
    assert(!memcmp(&f->queue,&Q,sizeof Q));
    assert(!memcmp(&f->selection,&S,sizeof S));
    assert(!memcmp(&f->list,&L,sizeof L));
    assert(!memcmp(f->cards,data_ov002_022cdc88,sizeof f->cards));
    assert(!memcmp(f->ranks,data_ov002_022ce088,sizeof f->ranks));
    LegacyEvents copy=E;
    if(!E.result)for(unsigned j=0;j<R.count;j++){
        assert(R.kind[j]==8 || R.kind[j]==9 || R.kind[j]==11);
        assert((R.value[j]>>18)==residue);
        copy.reactions.value[j]&=0x3ffff;
    }
    assert(!memcmp(&f->events,&copy,sizeof copy));
}
static void choose(int mode){
    int order[]={2,0,1};
    PcMenu m={.mode=-8,.entries=order,.count=3};
    assert(L.count==3 && L.phase==8 && func_ov002_021afaf0()==2);
    if(mode){
        int a=(mode-1)/2,b=(a+1+(mode-1)%2)%3;
        m.index=3-a-b;toggle(&m);
        m.index=a;toggle(&m);
        assert(m.total==2 && m.cursor);
        m.index=3-a-b;toggle(&m);
        assert(m.total==1 && func_ov002_021aff78(order[a])==1);
        m.index=b;toggle(&m);
        assert(m.total==2 && func_ov002_021aff78(order[b])==2);
        confirm(&m);
    }
    assert(D.dialogResult==2);
}
static void run(int p,int slot,int mode,int variant,unsigned random){
    memset(&D,0,sizeof D);memset(&E,0,sizeof E);memset(&Q,0,sizeof Q);memset(&S,0,sizeof S);
    D.turnPlayer=1-p;
    D.phase=3;
    D.randomSeed=random;
    data_ov002_022cd744[p]=!mode;
    data_ov002_022cd744[1-p]=0;
    D.players[0].lifePoints=D.players[1].lifePoints=8000;
    Ov002Player *r=&D.players[p];
    r->slots[slot]=(Ov002Slot){.card=word(p,1,0xfa7),.active=1};
    r->slots[5]=(Ov002Slot){.card=word(p,2,0x1362),.active=1};
    r->deckCount=5;
    int ids[]={0x1460,0x1318,0xfa7,0x148d,0xfa7};
    for(int i=0;i<5;i++)r->deck[i]=word(p,i+3,ids[i]);
    PcTrigger t={.id=0x1362,.side=p,.slot=5,.index=4+p};
    Ov002_AddTarget(&t,p,slot);
    drain();
    frames=0;
    L=(PcListState){0};
    memset(data_ov002_022cdc88,0,12);
    memset(data_ov002_022ce088,0,6);
    if(variant==1)r->slots[slot]=(Ov002Slot){0};
    if(variant==2)r->slots[slot].card=word(p,8,0xfa7);
    if(variant==3)r->deckCount=1;
    if(variant==4)r->deck[1]=word(p,4,0x11d8),r->deck[3]=word(p,6,0x106d);
    if(variant==5)t.flag2=1;
    /* Variants 1..5 interrupt resolution. The others cover position
     * and visibility, with and without Light of Intervention. */
    int old=variant>=6?variant-6:1;
    int light=variant>=10;
    old&=3;
    if(light)r->slots[6]=(Ov002Slot){.card=word(p,8,0x135d),.active=1};
    if(variant>=6){variant=0;r->slots[slot].active=old&1;r->slots[slot].value=old>>1;}
    E.result=128;
    int steps[]={126,125,124,123,123,123,122,121,120,0};
    int shortfall[]={110,100,0};
    int chosen[2]={0};
    for(int k=0;k<10 && E.result;k++){
        E.result=pass?pc_call_eur_hats(&t,NULL):pc_resolve_effect(&t,NULL);
        assert(E.result==(!variant?steps[k]:variant==4?shortfall[k]:0));
        if(E.result==124){
            choose(mode);
            for(int j=0;j<3;j++){
                int rank=func_ov002_021aff78(j);
                assert(rank>=0 && rank<=2);
                if(rank)chosen[rank-1]=data_ov002_022cdc88[j].index;
            }
            assert(chosen[0] && chosen[1] && chosen[0]!=chosen[1]);
        }
        if(!E.result){
            assert(Q.count==(!variant || variant==4));
            if(Q.count){
                assert(Q.entries[0].number==((p<<15)|0x54));
                assert(Q.entries[0].kind==(u16)D.randomSeed);
                assert(Q.entries[0].id==((u32)D.randomSeed>>16));
            }
        }
        check(&t);
        drain();
        for(int j=0;j<50 && func_ov002_02279b84();j++){
            check(&t);
            drain();
        }
        assert(!S.flag6);
        if(!variant && (k==4 || k==5)){
            int dest=t.target_slots[k-3];
            assert(dest<5 && r->slots[dest].card.index==(unsigned)chosen[k-4]);
        }
    }
    assert(!E.result);
    check(&t);
    if(variant){
        assert(!R.count && r->deckCount==(variant==3?1u:5u));
        return;
    }
    assert(r->deckCount==3);
    int left=0;
    for(int j=0;j<3;j++){
        int idx=r->deck[j].index;
        assert(idx>=3 && idx<=7 && idx!=chosen[0] && idx!=chosen[1]);
        assert(!(left&(1<<idx)));
        left|=1<<idx;
    }
    unsigned n=0;
    int seen=0;
    for(int j=0;j<3;j++){
        int dest=t.target_slots[j];
        assert(dest<5);
        Ov002Slot *s=r->slots+dest;
        assert(s->value && Ov002_SlotHasEffect(p,dest,0x1362));
        int index=s->card.index;
        seen|=index==1?1:index==chosen[0]?2:index==chosen[1]?4:0;
        int active=light && (index!=1 || (old&1));
        assert(s->active==active);
        if(index==1 && old==2+active)continue;
        assert(n<R.count);
        assert(R.kind[n]==(index!=1?8:(old&1)!=active?9:11));
        assert((R.value[n]&0x3ffff)==(unsigned)(2*index+p+(p<<9)+(dest<<10)+0x4000+(active<<15)));
        n++;
    }
    assert(seen==7 && n==R.count);
}
int main(int argc,char **argv){
    assert(argc==2 && card_open_eur(argv[1]) && duel_records_load("duel-records.bin"));
    static DuelCardTables db;CardData_SetWork(&db);CardData_Load(-1);
    unsigned total=0;
    for(int p=0;p<2;p++)for(int slot=0;slot<5;slot++)for(int mode=0;mode<7;mode++)
    for(int v=0;v<=13;v++){
        unsigned rng=4+slot+5*mode+35*p+70*v;
        pass=0;
        run(p,slot,mode,v,rng);
        limit=frames;
        pass=1;
        for(unsigned i=0;i<(v?3u:16384u);i++){
            residue=v?(unsigned[]){0,0x1fff,0x3fff}[i]:i;
            run(p,slot,mode,v,rng);
            assert(frames==limit);
            total++;
        }
    }
    assert(total==1149610);
    printf("Magical Hats %u paired resolutions\n",total);
}
