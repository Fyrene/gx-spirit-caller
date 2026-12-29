#undef NDEBUG
#include <assert.h>
#include <stdio.h>
#include <string.h>
#include "card.h"
#include "card_assets.h"
#include "records.h"
#include "game/ov002_selection.h"
#include "command_queue.h"
/* Observe the live count at each selector call, then run the native scan. */
#define Ov002_AiTryReplyCard scan_candidate
#include "replies/candidate.c"
#undef Ov002_AiTryReplyCard
#define E gOv002_Chain
#define R E.reactions
#define D gOv002_Duel
#define S gOv002_Selection
extern int gOv002_PlayerTypes[];
extern int Ov002_RunChainsAndEvents(void),Ov002_RunSummonResponses(void),Ov002_RunSummonResponseEvent(int);
extern PcCommandQueue gOv002_CommandQueue;
static int visits,traps,expected,side,chain;
static unsigned depths[2];
/* Force both availability checks true so an empty board visits every row. */
int Ov002_HasChainReply(PcTrigger *p,int player,int mode){
    assert(p==E.entries+31+expected && mode==1 && player==side);
    return 1;
}
int Ov002_HasEventReply(int player,int mode){
    assert(player==side && (unsigned)mode<=1);
    return 1;
}
int Ov002_AiTryReplyCard(int player,const PcAiEntry *req,PcAiCard *previous){
    assert(player==side && E.secondary_count==(unsigned)expected);
    assert(previous==(chain?E.entries+31+expected:NULL));
    assert(expected>=0 && expected<16);
    visits++;
    if(Card_GetType(req->card)==23){
        traps++;
        depths[chain]|=1u<<expected;
    }
    assert(!scan_candidate(player,req,previous));
    return 0;
}
static void reset(int p,int n){
    memset(&D,0,sizeof D);
    memset(&E,0,sizeof E);
    memset(&S,0,sizeof S);
    memset(&gOv002_CommandQueue,0,sizeof gOv002_CommandQueue);
    D.turnPlayer=p;
    D.players[0].lifePoints=D.players[1].lifePoints=8000;
    gOv002_PlayerTypes[0]=gOv002_PlayerTypes[1]=1;
    E.depth=E.secondary_count=expected=n;
    for(int i=0;i<n;i++)E.entries[32+i]=(PcTrigger){.id=0xfa7,.side=p,.slot=0,.index=2+i};
}
int main(int argc,char **argv){
    assert(argc==2 && card_open_eur(argv[1]) && duel_records_load("duel-records.bin"));
    static DuelCardTables db;CardData_SetWork(&db);CardData_Load(-1);
    for(int p=0;p<2;p++)for(int n=1;n<=16;n++)for(int alt=0;alt<2;alt++){
        reset(p,n);
        int (*tick)(void)=alt?Ov002_RunSummonResponses:Ov002_RunChainsAndEvents;
        S.part1=3;
        E.chain_active=chain=1;
        E.chain_step=11;
        side=1-p;
        int before=visits;
        assert(tick());
        if(n==16){
            assert(!E.chain_active && E.resolving && visits==before);
        }else{
            assert(E.chain_step==13 && visits-before==295);
            side=p;
            assert(tick() && E.chain_step==15 && visits-before==590);
            assert(tick() && !E.chain_active && E.resolving);
        }
        /* Resume at each decrement, without invoking unrelated effects. */
        for(int j=n;j;j--){
            E.resolution_step=101;
            assert(tick() && E.secondary_count==(unsigned)(j-1));
        }
        assert(tick() && tick() && !E.resolving && !E.secondary_count);
        chain=expected=0;
        side=p;R.player=p;R.running=1;R.count=1;R.kind[0]=28;
        before=visits;
        assert(Ov002_RunChainsAndEvents() && R.step==50 && visits>before);
    }
    for(int p=0;p<2;p++)for(int n=0;n<=16;n++)for(int tag=31;tag<=33;tag++){
        reset(p,n);
        int before=visits;
        S.phase=3;S.player=p;S.slot=0;
        D.players[p].slots[0].card=(Ov002CardWord){.id=0xfa7,.index=2,.player=p};
        D.records[4+p].id=0xfa7;
        side=p;
        assert(!Ov002_RunSummonResponseEvent(tag));
        if(n>1)assert(visits==before && S.phase==8);
        else assert(visits>before && R.step==50 && S.phase==7);
    }
    /* A rejected last record reopens the ordinary reaction at count zero. */
    for(int p=0;p<2;p++)for(int n=1;n<=16;n++){
        reset(p,n);
        chain=E.depth=0;
        E.chain_active=1;R.player=side=p;R.count=1;R.kind[0]=28;
        int before=visits;
        for(int j=n;j;j--){
            E.chain_step=6;
            assert(Ov002_RunChainsAndEvents() && E.secondary_count==(unsigned)(j-1));
            assert(E.chain_active==(j>1) && visits==before);
        }
        expected=0;
        assert(R.running && Ov002_RunChainsAndEvents() && visits>before);
    }
    /* Force a saved answer on either offer. Placement needs a second tick.
     * Each final insertion returns to chain step 1 before another decision. */
    for(int p=0;p<2;p++)for(int n=1;n<16;n++)for(int who=0;who<2;who++)
    for(int action=0;action<3;action++){
        reset(p,n);
        chain=E.chain_active=1;
        E.chain_step=who?14:12;
        R.reserved=11;
        side=who?p:1-p;
        D.selectedPlayer=D.selectionPlayer=side;
        D.selectedArea=action?11:5;D.selectedAction=3;D.selectionDone=1;
        D.selectedId=action==1?0xfa7:0x1318;
        D.selectedCopy=40+side;
        D.records[40+side].id=D.selectedId;
        Ov002CardWord card={.id=D.selectedId,.player=side,.index=20};
        if(action){
            D.players[side].handCount=1;
            D.players[side].hand[0]=card;
        }else D.players[side].slots[5].card=card;
        int before=visits;
        assert(Ov002_RunChainsAndEvents() && R.reserved==30);
        assert(Ov002_RunChainsAndEvents());
        if(action==2){
            assert(R.reserved==31 && E.secondary_count==(unsigned)n);
            assert(Ov002_RunChainsAndEvents());
        }
        assert(E.chain_step==1 && E.secondary_count==(unsigned)(n+1));
        assert(E.entries[32+n].id==card.id && !D.selectionDone && visits==before);
    }
    assert(visits==71148 && traps==45492);
    assert(depths[0]==3 && depths[1]==0xfffe);
    printf("reply gates %d candidates, %d type 23, reaction %x chain %x\n",visits,traps,depths[0],depths[1]);
}
