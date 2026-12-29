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
#define D gOv002_Duel
#define E gOv002_Chain
#define R E.reactions
#define Q gOv002_CommandQueue
extern PcCommandQueue Q;
#include "card_list_storage.h"
#include "links/trigger_actions.h"
#include "game/ov002_selection.h"
#define S gOv002_Selection
#define L gOv002_CardList
extern int gOv002_PlayerTypes[];
extern int Ov002_RunSummon(void);
extern void Ov002_DispatchCommand(void);
void Ov002_ShowPrompt(int p,int msg){assert(p>=0 && msg>0);}
int Ov002_StartScreenCommand(int cmd,int a,int b,int c){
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
extern int Ov002_GetListSelectionLimit(void),Ov002_GetCardListCount(void),Ov002_GetListSelectionOrder(int);
#define Ov002_RequestDialogClose(m) ((void)(m))
#define Ov002_DrawDialogChoice(m,i) ((void)(m),(void)(i))
/* MENU */
#undef Ov002_RequestDialogClose
#undef Ov002_DrawDialogChoice
unsigned residue;
extern int pc_call_eur_hats(PcTrigger *,PcTrigger *);
static int pass,frames,limit,reply;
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
        memcpy(f->cards,gOv002_CardListCards,sizeof f->cards);
        memcpy(f->ranks,gOv002_CardListAreas,sizeof f->ranks);
        return;
    }
    assert(frames<=limit);
    assert(!memcmp(&f->duel,&D,sizeof D));
    assert(!memcmp(&f->trigger,t,sizeof *t));
    assert(!memcmp(&f->queue,&Q,sizeof Q));
    assert(!memcmp(&f->selection,&S,sizeof S));
    assert(!memcmp(&f->list,&L,sizeof L));
    assert(!memcmp(f->cards,gOv002_CardListCards,sizeof f->cards));
    assert(!memcmp(f->ranks,gOv002_CardListAreas,sizeof f->ranks));
    LegacyEvents copy=E;
    if(reply)for(int j=0;j<48;j++){
        PcTrigger *a=copy.entries+j;
        if(!a->id)continue;
        assert(a->id==reply && (a->kind==8 || a->kind==9));
        assert((a->value>>18)==residue);
        a->value&=0x3ffff;
    }
    for(unsigned j=0;j<32;j++){
        if(R.value[j]==f->events.reactions.value[j])continue;
        assert(reply || !E.result);
        assert(R.kind[j]==8 || R.kind[j]==9 || R.kind[j]==11);
        assert((R.value[j]>>18)==residue);
        copy.reactions.value[j]&=0x3ffff;
    }
    assert(!memcmp(&f->events,&copy,sizeof copy));
}
static void choose(int mode){
    int order[]={2,0,1};
    PcMenu m={.mode=-8,.entries=order,.count=3};
    assert(L.count==3 && L.phase==8 && Ov002_GetListSelectionLimit()==2);
    if(mode){
        int a=(mode-1)/2,b=(a+1+(mode-1)%2)%3;
        m.index=3-a-b;toggle(&m);
        m.index=a;toggle(&m);
        assert(m.total==2 && m.cursor);
        m.index=3-a-b;toggle(&m);
        assert(m.total==1 && Ov002_GetListSelectionOrder(order[a])==1);
        m.index=b;toggle(&m);
        assert(m.total==2 && Ov002_GetListSelectionOrder(order[b])==2);
        confirm(&m);
    }
    assert(D.dialogResult==2);
}
static void run(int p,int slot,int mode,int variant,unsigned random){
    memset(&D,0,sizeof D);memset(&E,0,sizeof E);memset(&Q,0,sizeof Q);memset(&S,0,sizeof S);
    D.turnPlayer=1-p;
    D.phase=3;
    D.randomSeed=random;
    gOv002_PlayerTypes[p]=!mode;
    gOv002_PlayerTypes[1-p]=0;
    D.players[0].lifePoints=D.players[1].lifePoints=8000;
    Ov002Player *r=&D.players[p];
    r->slots[slot]=(Ov002Slot){.card=word(p,1,0xfa7),.active=1};
    r->slots[5]=(Ov002Slot){.card=word(p,2,0x1362),.active=1};
    r->deckCount=5;
    int ids[]={0x1460,0x1318,0xfa7,0x148d,0xfa7};
    for(int i=0;i<5;i++)r->deck[i]=word(p,i+3,ids[i]);
    if(reply){
        D.players[1-p].slots[5].card=word(1-p,9,reply);
        if(reply==0x192e)for(int j=0;j<3;j++)
            D.players[1-p].slots[j]=(Ov002Slot){.card=word(1-p,10+j,0xfa7),.active=1};
        gOv002_PlayerTypes[1-p]=1;
    }
    PcTrigger t={.id=0x1362,.side=p,.slot=5,.index=4+p};
    Ov002_AddTarget(&t,p,slot);
    drain();
    frames=0;
    L=(PcListState){0};
    memset(gOv002_CardListCards,0,12);
    memset(gOv002_CardListAreas,0,6);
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
                int rank=Ov002_GetListSelectionOrder(j);
                assert(rank>=0 && rank<=2);
                if(rank)chosen[rank-1]=gOv002_CardListCards[j].index;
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
        for(int j=0;j<50 && Ov002_RunSummon();j++){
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
        assert((R.value[n]>>18)==(pass?residue:0));
        assert((R.value[n]&0x3ffff)==(unsigned)(2*index+p+(p<<9)+(dest<<10)+0x4000+(active<<15)));
        n++;
    }
    assert(seen==7 && n==R.count);
    if(!reply)return;
    extern int Ov002_RunDuelPlayStep(void);
    unsigned first=R.kind[0]==11;
    u32 value=R.value[first];
    int kind=R.kind[first];
    int primary=0,promoted=0,targeted=0;
    for(int k=0;k<64 && (R.running||E.primary_count||E.chain_active||E.resolving);k++){
        assert(!Ov002_RunDuelPlayStep());
        if(E.primary_count){
            assert(E.primary_count==1 && E.entries[0].id==reply);
            assert(E.entries[0].kind==kind && E.entries[0].value==value);
            primary=1;
        }
        if(E.secondary_count){
            PcTrigger *a=E.entries+32;
            assert(primary && E.secondary_count==1 && a->id==reply);
            assert(a->kind==kind && a->value==value && a->side==1-p);
            promoted=1;
            if(E.chain_step==6){
                assert(a->target_count==1+(reply==0x192e));
                u16 first_target=a->target_slots[0];
                assert((first_target&1)==p && ((first_target>>5)&511)>0);
                int dest=(first_target>>1)&15;
                assert(dest<5 && r->slots[dest].card.id);
                assert(((first_target>>5)&511)==2*(int)r->slots[dest].card.index+p);
                if(reply==0x192e)assert((a->target_slots[1]&1)==1-p);
                targeted=1;
            }
        }
        check(&t);
        drain();
    }
    check(&t);
    assert(primary && promoted && targeted);
    assert(!R.running && !E.primary_count && !E.secondary_count && !E.chain_active && !E.resolving);
    Ov002Player *other=&D.players[1-p];
    assert(other->graveCount==1 && other->grave[0].id==reply);
    int dd=reply==0x192e;
    assert(r->removedCount==(unsigned)dd && other->removedCount==(unsigned)dd);
    if(dd)assert(other->removed[0].id==0xfa7);
    else{
        int faceup=0;
        for(int i=0;i<5;i++)faceup+=!!r->slots[i].active;
        assert(faceup==1);
    }
}
int main(int argc,char **argv){
    assert(argc==2 && card_open_eur(argv[1]) && duel_records_load("duel-records.bin"));
    static DuelCardTables db;CardData_SetWork(&db);CardData_Load(-1);
    static int offsets[1000];db.dialog_offsets=offsets;db.dialog="decline";
    unsigned total=0;
    for(int p=0;p<2;p++)for(int dd=0;dd<2;dd++)for(int old=0;old<4;old++){
        reply=dd?0x192e:0x140f;
        int slot=(p+2*dd+old)%5;
        int mode=(old+dd+2*p)%7;
        unsigned rng=old*234567+dd*12345+p*123456789;
        pass=0;
        run(p,slot,mode,6+old,rng);
        limit=frames;
        pass=1;
        for(residue=0;residue<16384;residue++){
            run(p,slot,mode,6+old,rng);
            assert(frames==limit);
            total++;
        }
    }
    printf("Hats AI %u paired replies\n",total);
    assert(total==262144);
    total=0;reply=0;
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
