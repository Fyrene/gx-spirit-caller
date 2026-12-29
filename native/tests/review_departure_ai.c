#undef NDEBUG
#include <assert.h>
#include <stdio.h>
#include <string.h>
#include "card.h"
#include "card_assets.h"
#include "records.h"
#include "list_owner.h"
#include "fits/fits.h"
#include "replies/selector.h"
#include "replies/tests.h"

#define D gOv002_Duel
#define E gOv002_Chain
#define R E.reactions
static int attack,owner,zone;
int Ov002_GetSlotAttack(int p,int slot){
    assert(p==owner && slot==zone);
    return attack;
}
static const struct { int row,id; PcAiTest *fn; } rows[]={
    {32,0x1a38,test_Ov002_AiHasNoOwnSummonEvent},
    {33,0x1517,test_Ov002_AiHasNoOwnSummonEvent},
    {34,0x1932,test_Ov002_AiHasNoOwnSummonEvent},
    {35,0x1300,test_Ov002_AiHasNoOwnSummonEvent},
    {36,0x12fd,test_Ov002_AiRepliesWithSolemnJudgment},
    {45,0x12cd,test_Ov002_AiRepliesWithChainDestruction},
    {46,0x16e0,test_Ov002_AiHasNoOwnSummonEvent},
    {47,0x1518,test_Ov002_AiHasNoOwnSummonEvent},
};
int main(int argc,char **argv){
    assert(argc==2 && card_open_eur(argv[1]) && duel_records_load("duel-records.bin"));
    static DuelCardTables db;CardData_SetWork(&db);CardData_Load(-1);
    unsigned n=0,yes=0,found=0,picks=0;
    for(int p=0;p<2;p++)for(int side=0;side<2;side++)
    for(int state=0;state<8;state++){
        memset(&D,0,sizeof D);memset(&E,0,sizeof E);
        owner=p;zone=state%5;
        int active=state!=0,copy=state!=1;
        attack=(int[]){1000,1000,1000,1001,2000,2001,1000,1000}[state];
        D.players[side].lifePoints=state==7?2501:2500;
        D.players[p].slots[zone]=(Ov002Slot){.card={.id=0xfa7,.player=p,.index=3},.active=active};
        D.records[6+p].id=0xfa7;
        D.players[p].deckCount=copy;
        D.players[p].deck[0]=(Ov002CardWord){.id=0xfa7,.player=p,.index=4};
        D.records[8+p].id=0xfa7;
        R.count=32;
        for(unsigned j=0;j<32;j++){
            R.kind[j]=j%2?9:11;
            R.value[j]=6+p+(p<<9)+(zone<<10)+0x4000;
        }
        for(unsigned hi=0;hi<65536;hi++){
            unsigned a=16*p+8*side+state,b=31-a;
            int match=state!=6,flip=state==7;
            R.kind[a]=match?8:9;
            R.value[a]=(6+p)|(p<<9)|(zone<<10)|0x4000|(flip<<16)|(hi<<18);
            R.kind[b]=28;
            R.value[b]=(8+p)|(p<<9)|(p<<11)|(14<<12)|(hi<<16);
            for(unsigned j=0;j<sizeof rows/sizeof *rows;j++){
                const PcAiEntry *row=&gOv002_AiEventReplyCards[rows[j].row];
                assert(row->card==(unsigned)rows[j].id && row->function==rows[j].fn);
                PcTrigger t={.side=side,.id=row->card};
                int expect=!match || (p^flip)!=side;
                if(t.id==0x12fd && D.players[side].lifePoints>2500)expect=0;
                if(t.id==0x12cd)expect=match && p!=side && active && copy && attack<=2000;
                assert(row->function(&t,NULL)==expect);
                yes+=expect;
            }
            PcTrigger x={.side=side,.id=0x12cd},y={.side=side,.id=0x16e0};
            int fit=match && active;
            assert(fit_func_ov002_021eae2c(&x,p,zone)==(fit && attack<=2000));
            assert(fit_Ov002_FitsSlotChainDisappearance(&y,p,zone)==(fit && attack<=1000));
            found+=fit && attack<=1000;
            for(int r=45;r<=46;r++){
                const PcAiEntry *row=&gOv002_AiEventReplyCards[r];
                D.players[side].slots[5].card=(Ov002CardWord){.id=row->card,.player=side,.index=6};
                D.records[12+side].id=row->card;
                D.selectionDone=0;
                int expect=fit && (r==45?(p!=side && copy && attack<=2000):
                                           ((p^flip)!=side && attack<=1000));
                assert(Ov002_AiTryReplyCard(side,row,NULL)==expect);
                assert((int)D.selectionDone==expect && !D.players[side].slots[5].active);
                if(expect){
                    assert((int)D.selectedPlayer==side && D.selectedArea==5 && D.selectedAction==3);
                    assert((unsigned)D.selectedId==row->card);
                    picks++;
                }
            }
            R.kind[a]=a%2?9:11;R.kind[b]=b%2?9:11;
            n++;
        }
    }
    assert(picks==917504);
    assert(n==2097152 && yes==8650752 && found==786432);
    printf("Departure AI %u queues, %u replies, %u disappearance fits, %u picks\n",n,yes,found,picks);
}
