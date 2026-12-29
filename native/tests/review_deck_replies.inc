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
extern int Ov002_CanActivateSlotAgainstEffect(int,int,int,void *);
extern void Ov002_RecordSelectedAction(int,int,int,int);
extern int Ov002_StartPendingChain(void);
extern int gOv002_DuelInfo[];
extern void Ov002_QueueSendDeckTop(int,int,int,int);
extern void Ov002_CommandSendDeckTop(void);
extern void Ov002_CommandFlipCard(void);
extern void Ov002_CommandMoveCopy(void),Ov002_CommandAddSlotEffect(void);
typedef struct {int n,args[64];} Screen;
static Screen screen;
int Ov002_StartScreenCommand(int cmd,int a,int b,int c){
    assert(screen.n<=60);
    int args[]={cmd,a,b,c};
    memcpy(screen.args+screen.n,args,sizeof args);
    screen.n+=4;
    assert(cmd==7 || cmd==0x18 || cmd==0x47 || cmd==0x1a || cmd==0x43 || cmd==0x24);
    return 1;
}
static void setup(int id,int p){
    screen=(Screen){0};
    memset(&D,0,sizeof D);memset(&E,0,sizeof E);memset(&Q,0,sizeof Q);
    gOv002_DuelInfo[1]=D.turnPlayer=p;
    D.players[0].lifePoints=D.players[1].lifePoints=8000;
    D.phase=2;
    D.players[p].deckCount=1;
    D.players[p].deck[0]=(Ov002CardWord){.id=id,.index=1,.player=p};
    D.records[2+p].id=id;
    D.players[p].slots[0]=(Ov002Slot){.card={.id=0xfa7,.index=2,.player=p},.active=1};
    D.records[4+p].id=0xfa7;
    for(int j=0;j<2;j++){
        int t=j==p?0x12ff:0x1849;
        D.players[j].slots[5].card=(Ov002CardWord){.id=t,.index=3,.player=j};
        D.records[6+j].id=t;
        D.players[j].handCount=1;
        D.players[j].hand[0]=(Ov002CardWord){.id=0xfa7,.index=4,.player=j};
        D.records[8+j].id=0xfa7;
    }
    Ov002_QueueSendDeckTop(p,1,1,0);
    assert(R.count==1 && R.kind[0]==28 && E.primary_count==1);
    assert(Q.count==1 && (Q.entries[0].number&0x7fff)==0x56);
    Q.current=Q.entries[--Q.count];Q.active=1;
    for(int j=0;j<5;j++)Ov002_CommandSendDeckTop();
    assert(!Q.active && !D.players[p].deckCount && D.players[p].graveCount==1);
    assert(Ov002_StartPendingChain() && E.secondary_count==1);
    assert(E.entries[32].id==id && R.value[0]==E.entries[32].value);
    /* Resume at the offer boundary after promotion. */
    R.blocked=1;
    E.depth=1;
}
static void reply(int side,PcTrigger *prev,int n){
    assert(Ov002_CanActivateSlotAgainstEffect(side,side,5,prev));
    D.selectionPlayer=side;
    Ov002_RecordSelectedAction(side,5,0,3);
    pc_field_effect(prev);
    assert(E.secondary_count==(unsigned)n && !D.selectionDone);
    PcTrigger *r=prev+1;
    assert(r->id==D.players[side].slots[5].card.id && r->kind==28 && r->value==R.value[0]);
    assert(Q.count==1 && (Q.entries[0].number&32767)==0x35);
    Q.current=Q.entries[--Q.count];Q.active=1;Q.next=0;
    for(int j=0;j<4;j++)Ov002_CommandFlipCard();
    assert(!Q.active && D.players[side].slots[5].active);
    assert(pc_chain_dispatch(r,prev,0)==1);
    E.depth=n;
}
extern int Ov002_RunHandDiscardOrSendRequest(int,int,int);
int Ov002_ShowHandCardPrompt(int x){assert(x==0xeb);return 1;}
static void cost(int side){
    assert(D.requestPlayer==side && D.requestValues[1]==16);
    assert(!Ov002_RunHandDiscardOrSendRequest(side,1,16));
    assert(!Ov002_RunHandDiscardOrSendRequest(side,1,16) && D.selectionKind==9);
    Ov002_RecordSelectedAction(side,11,0,11);
    assert(!Ov002_RunHandDiscardOrSendRequest(side,1,16));
    assert(!Ov002_RunHandDiscardOrSendRequest(side,1,16));
    assert(Ov002_RunHandDiscardOrSendRequest(side,1,16));
    assert(Q.count==2 && Q.entries[0].number==0x3f && (Q.entries[1].number&32767)==0x36);
    /* Run the copy move after its display step. */
    Q.current=Q.entries[0];Q.next=1;
    Ov002_CommandMoveCopy();
    assert(Q.next==2 && !D.players[side].handCount && D.players[side].graveCount==1);
    Q.current=Q.entries[1];Ov002_CommandAddSlotEffect();Q.count=0;
    D.requestActive=0;
}
static struct Snapshot {
    Screen ui;
    Ov002Duel duel;
    LegacyEvents events;
    PcCommandQueue queue;
} base,zero;
static void capture(struct Snapshot *s){
    s->ui=screen;
    memcpy(&s->duel,&D,sizeof D);
    memcpy(&s->events,&E,sizeof E);
    memcpy(&s->queue,&Q,sizeof Q);
}
extern int Ov002_CanResolveLink(void *);
int main(int argc,char **argv){
    assert(argc==2 && card_open_eur(argv[1]) && duel_records_load("duel-records.bin"));
    static DuelCardTables db;CardData_SetWork(&db);CardData_Load(-1);
    const int ids[]={/* CATALOG */};
    int rejected=0,accepted=0;
    for(unsigned i=0;i<6;i++)for(int p=0;p<2;p++){
        setup(ids[i],p);
        assert(db.indices[ids[i]-4000]);
        capture(&base);
        u32 low=R.value[0];
        assert(low==(0xe000u|(p<<9)|((1-p)<<11)|(2+p)));
        for(int counter=0;counter<=(ids[i]!=0x1309);counter++)
        for(unsigned hi=0;hi<=65535;hi++){
            screen=base.ui;
            memcpy(&D,&base.duel,sizeof D);
            memcpy(&E,&base.events,sizeof E);
            memcpy(&Q,&base.queue,sizeof Q);
            PcTrigger *r=E.entries+32;
            u32 word=(hi<<16)|low;
            /* Preserve the same EUR stack residue in every promoted copy. */
            R.value[0]=r->value=E.entries[0].value=word;
            if(ids[i]==0x1309){
                assert(!Ov002_CanActivateSlotAgainstEffect(1-p,1-p,5,r));
                rejected++;
            }else{
                reply(1-p,r,2);
                assert(D.requestActive && D.requestKind==2 && D.requestValues[0]==1);
                cost(1-p);
                if(counter)reply(p,r+1,3);
                PcTrigger *target=r+counter;
                /* Resolve the top record directly, leaving any life cost queued. */
                assert(!pc_resolve_effect(target+1,target));
                assert((target->copy_bits&14)==14 && !Ov002_CanResolveLink(target));
                assert(Q.count==(counter?5u:1u));
                accepted++;
            }
            assert(R.count==1 && R.value[0]==word && E.entries[0].value==word);
            R.value[0]=E.entries[0].value=low;
            for(unsigned k=0;k<E.secondary_count;k++){
                assert(r[k].kind==28 && r[k].value==word);
                r[k].value=low;
            }
            if(!hi)capture(&zero);
            assert(!memcmp(&zero.ui,&screen,sizeof screen));
            assert(!memcmp(&zero.duel,&D,sizeof D));
            assert(!memcmp(&zero.events,&E,sizeof E));
            assert(!memcmp(&zero.queue,&Q,sizeof Q));
        }
    }
    assert(rejected==131072 && accepted==1310720);
    printf("deck replies %d accepted %d refused\n",accepted,rejected);
}
