#include "links/slot_selection.h"
#include "duel_commands.h"
#include "list_owner.h"
#include <stdio.h>
#include <string.h>
#define CHECK(x) do { if(!(x)){fprintf(stderr,"%d %s\n",__LINE__,#x);return 1;} } while(0)
#define Ov002_StartSlotSelection review_start8
#define Ov002_AiPickFilteredEffectTarget review_ai_pick
#include "../../src/overlay002/Ov002_StartSlotSelection.c"
#undef Ov002_AiPickFilteredEffectTarget
#undef Ov002_StartSlotSelection
extern void review_start10(int,int,int),review_commit_pick(int,int,int,int);
extern void Ov002_RecordSelectedAction(int,int,int,int);
extern int gOv002_AiState;
static unsigned reads,ai;
int *review_word(int p,int area,int index) {
    reads++;
    return Ov002_GetCardWord(p,area,index);
}
void review_ai_pick(int p,int card,int ref) {
    ai++;
    Ov002_AiPickFilteredEffectTarget(p,card,pc_slot_filter(ref));
}
static int start(void) {
    Ov002Duel *d=&gOv002_Duel;
    int refs[]={0x021f27b4,0x021f208c,0x022575c8,0x0225764c,0x022410f0};
    for(int p=0;p<2;p++)for(int cpu=0;cpu<=1;cpu++)
    for(int kind=8;kind<=10;kind+=2)for(unsigned i=0;i<sizeof refs/sizeof *refs;i++){
        /* No selectable slot. Exercise the real AI handoff without a random pick. */
        memset(d,0,sizeof *d);
        for(int side=0;side<2;side++)for(int j=0;j<=10;j++)d->players[side].slots[j].flags=4;
        d->selectionDone=7;
        d->selectionPlayer=1-p;
        d->actionRunning=3;
        d->selectionFilter=-1;
        d->selectionKind=6;
        d->selectionCard=-1;
        Ov002Duel before=*d;
        PcTrigger owner={.id=0x1267,.side=p};
        PcTrigger *saved=pc_swap_list_owner(&owner);
        gOv002_PlayerTypes[p]=cpu;
        gOv002_AiState=-1;
        ai=0;
        (kind==8?review_start8:review_start10)(p,0x1267,refs[i]);
        CHECK(ai==(unsigned)cpu && gOv002_AiState==(cpu?p:-1));
        Ov002Duel expected=*d;
        *d=before;
        gOv002_AiState=-1;
        PcFit *filter=pc_slot_filter(refs[i]);
        CHECK(filter);
        (kind==8?Ov002_StartSlotSelection:Ov002_StartKind10SlotSelection)(p,0x1267,filter);
        CHECK(gOv002_AiState==(cpu?p:-1) && !memcmp(d,&expected,sizeof *d));
        CHECK(pc_swap_list_owner(saved)==&owner);
    }
    return 0;
}
static int commit(void) {
    Ov002Duel *d=&gOv002_Duel;
    unsigned count=0;
    for(int p=0;p<2;p++)for(int area=0;area<=15;area++){
        const int cap[]={80,30,80,110,110};
        int limit=area<11?11-area:cap[area-11];
        for(int i=0;i<limit;i++)for(int owner=0;owner<2;owner++){
            memset(d,0,sizeof *d);
            d->selectionKind=10;
            d->actionState=7;
            d->selectedCopy=-1;
            d->selectedId=-1;
            Ov002CardWord *w=Ov002_GetCardWord(p,area,i);
            *w=(Ov002CardWord){.id=0x1316,.index=255-i,.player=owner};
            if(area<=4 && area+i<=4){
                w->id=0x19a6;
                d->players[p].slots[area+i].active=1;
            }
            Ov002Duel before=*d;
            reads=0;
            review_commit_pick(p,area,i,11);
            CHECK(reads==3 && d->selectedCopy==(255-i)*2+owner);
            CHECK(d->selectedId==(area<=4 && area+i<=4?0x18f9:0x1316));
            Ov002Duel expected=*d;
            *d=before;
            Ov002_RecordSelectedAction(p,area,i,11);
            CHECK(!memcmp(d,&expected,sizeof *d));
            count++;
        }
    }
    printf("40 selector starts, %u full selection comparisons\n",count);
    return 0;
}
int main(void) {
    CHECK(!start());
    CHECK(!commit());
    return 0;
}
