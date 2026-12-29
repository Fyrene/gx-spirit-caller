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
#include "chain.c"
#define D gOv002_Duel
#define E gOv002_Chain
#define R E.reactions
#define Q gOv002_CommandQueue
extern PcCommandQueue Q;
extern int Ov002_CanActivateSlotAgainstEffect(int,int,int,void *);
extern void Ov002_RecordSelectedAction(int,int,int,int);
extern int Card_IsFusion(int),Card_IsToken(int);
extern int gOv002_DuelInfo[];
extern int Ov002_RunDuelPlayStep(void);
extern void Ov002_DispatchCommand(void);
extern u32 gOv002_LinkState;
extern int gOv002_PlayerTypes[];
extern int Card_GetDeckLimit(int);

int Ov002_AskForCoinChoice(int id){assert(id==0x38);D.dialogResult=1;return 1;}
int Ov002_StartScreenCommand(int cmd,int a,int b,int c){
    (void)a;(void)b;(void)c;assert(cmd>0);return 1;
}
static int mills;
#ifdef DECK_LIFETIME
static void check_frame(void);
#endif
static void drain(void){
#ifdef DECK_LIFETIME
    check_frame();
#endif
    for(unsigned i=0;i<Q.count;i++){
        Q.current=Q.entries[i]; Q.active=1; Q.next=0;
        int cmd=Q.current.number&32767;
        if(cmd==0x56 && !Q.current.flags){
            assert(mills<2 && Q.current.kind==7+mills);
            assert((Q.current.number>>15)==(D.turnPlayer^(1-mills)));
            mills++;
        }
        for(int j=0;j<90 && Q.active;j++)Ov002_DispatchCommand();
        assert(!Q.active);
    }
    Q.count=0;
}
static Ov002CardWord word(int side,int i,int id){
    D.records[2*i+side].id=id;
    return (Ov002CardWord){.id=id,.index=i,.player=side};
}
static void tick(void){
    assert(!Ov002_RunDuelPlayStep() && !D.idle);
    drain();
    if(D.requestActive){
        assert(D.requestKind==21);
        assert(D.requestValues[1]==(mills?257:1));
        assert(!Ov002_RunDuelPlayStep() && D.requestState==1);
        drain();
        assert(!Ov002_RunDuelPlayStep() && !D.requestActive && !D.replyValues[1]);
    }
}
static void board(int s,int knights){
    Ov002Player *r=&D.players[s];
    r->lifePoints=8000;
    int p=D.turnPlayer;
    r->slots[0]=(Ov002Slot){.card=word(s,1,0x1771),.active=1};
    if(knights==3 && s==p)
        r->slots[1]=(Ov002Slot){.card=word(s,19,0x1771),.active=1};
    r->slots[5].card=word(s,2,0x151d);
    r->graveCount=s==p?7:1;
    int ids[]={0x1309,0x1309,0x1309,0x12a2,0x12a2,0x12a2,0x19fe};
    for(int j=0;j<7;j++)r->deck[j]=word(s,10+j,ids[j]);
    r->deckCount=7;
    int filler=4007;
    for(int j=1;j<=40;j++){
        if(D.records[2*j+s].id)continue;
        while(filler<0x106d && (!Card_GetIndex(filler) || !Card_IsMonster(filler) || Card_IsFusion(filler) ||
              Card_IsToken(filler) || !Card_GetDeckLimit(filler)))filler++;
        assert(filler<0x106d);
        Ov002CardWord card=word(s,j,filler++);
        if(j>=3 && j<3+(int)r->graveCount)r->grave[j-3]=card;
        else r->deck[r->deckCount++]=card;
    }
    assert(r->deckCount+r->graveCount+2+(knights==3 && s==p)==40);
    for(int i=1;i<=40;i++){
        int id=D.records[2*i+s].id,n=0;
        assert(Card_GetIndex(id) && !Card_IsFusion(id) && !Card_IsToken(id));
        for(int j=1;j<=i;j++)n+=D.records[2*j+s].id==id;
        assert(n<=Card_GetDeckLimit(id));
    }
}
static void load_cards(int argc,char **argv){
    assert(argc==2 && card_open_eur(argv[1]) && duel_records_load("duel-records.bin"));
    static DuelCardTables db;CardData_SetWork(&db);CardData_Load(-1);
    static int offsets[256];db.dialog_offsets=offsets;db.dialog="decline";
}
static void build(int p,int knights){
    mills=0;
    memset(&D,0,sizeof D);memset(&E,0,sizeof E);memset(&Q,0,sizeof Q);
    gOv002_DuelInfo[1]=D.turnPlayer=p;
    gOv002_LinkState=0;
    D.phase=2;
    /* The AI calls zero. Both real tosses miss, including the RNG
     * advance in the animation command between the two tosses. */
    D.randomSeed=4;
    gOv002_PlayerTypes[p]=0;
    gOv002_PlayerTypes[1-p]=1;
    board(p,knights);board(1-p,knights);
    assert(Ov002_CanActivateSlotAgainstEffect(p,p,5,NULL));
    D.selectionPlayer=p;
    Ov002_RecordSelectedAction(p,5,0,3);
    pc_field_effect(NULL);
    drain();
    assert(E.primary_count==1);
    tick();
    for(int i=0;i<20 && E.chain_step!=11;i++)tick();
    assert(E.chain_step==11 && E.secondary_count==1);
    PcTrigger *prev=E.entries+32;
    assert(Ov002_CanActivateSlotAgainstEffect(1-p,1-p,5,prev));
    tick();
    assert(E.chain_step==12 && R.reserved==11 && D.selectedId==0x151d);
    tick();tick();
    assert(E.chain_step==1 && E.secondary_count==2);
    for(int i=0;i<20 && E.chain_step!=11;i++)tick();
    assert(E.chain_step==11 && E.secondary_count==2);
    tick();
    assert(E.chain_step==12 && R.reserved==2 && !R.result);
    D.dialogResult=0;
    tick();tick();
    assert(E.chain_step==15);
    tick();
    for(int i=0;i<100 && E.resolving;i++)tick();
    assert(!E.resolving && mills==2 && E.primary_count==14);
    for(int i=0;i<14;i++){
        PcTrigger *t=E.entries+i;
        int side=(i<7)^p;
        assert(t->id==(i%7<3?0x1309:i%7<6?0x12a2:0x19fe));
        assert(t->side==side && t->index==2*(10+i%7)+side);
        assert(t->slot==14 && t->kind==28 && t->mode==2);
    }
    tick();
    for(int i=0;i<140 && E.chain_step!=11;i++)tick();
    assert(E.chain_step==11 && E.secondary_count==14 && E.depth==14);
    assert(!E.primary_count && E.entries[45].id==0x19fe);
}
#ifndef DECK_LIFETIME
/* Only the extracted step sees this observer. Stop before any write
 * to record 17. The local dispatcher above uses production insertion. */
static int attempts,full;
static void observe(int mode,u32 packed,int index,u32 ordinal){
    int p=D.turnPlayer,second=D.players[p].slots[1].card.id!=0;
    int side=attempts<=second?p:1-p;
    int slot=second && attempts==1;
    assert(mode==1 && ordinal==(unsigned)attempts);
    assert(packed==(((u32)side<<31)|0x201771u|((u32)slot<<16)));
    assert(index==2*(slot?19:1)+side);
    attempts++;
    if(E.secondary_count==16){full++;return;}
    Ov002_QueuePackedEffect(mode,packed,index,ordinal);
}
#define Ov002_QueuePackedEffect observe
/* STEPS */
#undef Ov002_QueuePackedEffect

static void run(int p,int knights){
    build(p,knights);
    LegacyEvents before=E,after;
    for(int pc=0;pc<2;pc++){
        E=before;
        attempts=full=0;
        assert(pc?current(&E):original(&E));
        assert(attempts==knights && full==knights-2 && E.secondary_count==16);
        assert(E.entries[46].id==0x1771 && E.entries[47].id==0x1771);
        if(!pc)after=E;
        else assert(!memcmp(&after,&E,sizeof E));
    }
}
int main(int argc,char **argv){
    load_cards(argc,argv);
    for(int p=0;p<2;p++)for(int n=2;n<=3;n++)run(p,n);
    puts("Fiend Comedian 4 chains, 14 deck triggers each, 2 stops before entry 17");
}
#endif
