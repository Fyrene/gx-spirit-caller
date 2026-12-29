#include "links/trigger_actions.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

Ov002Duel gOv002_Duel;
static PcTrigger trigger;
static int stack_side=-1;
static unsigned response, checks;
typedef struct { unsigned calls, id, mask, dest, flags; } Trace;
static Trace trace;
int Card_IsFusion(int id)
{
    if (trace.id || trace.calls) abort();
    trace.id=id;
    return id&1;
}
int observe_move(unsigned mask,int dest,int flags)
{
    trace.calls++;
    trace.mask=mask;
    trace.dest=dest;
    trace.flags=flags;
    return (int)response;
}
u32 pc_move_trigger_slots(PcTrigger *self,u32 mask,int dest,int flags)
{
    if (stack_side<0) {
        if (self!=&trigger) abort();
    } else {
        PcTrigger expected={.side=stack_side};
        if (memcmp(self,&expected,sizeof expected)) abort();
    }
    return observe_move(mask,dest,flags);
}

extern void eur_card(int,int,unsigned);
extern void eur_stack(int,int);
extern int eur_other(int,int,int,int,int);
extern int Ov002_MoveSlotByEffect(PcTrigger *,int,int,int,int);
extern int eur_masked(int,int);
extern int Ov002_TributeSlots(PcTrigger *,int);
#define COMPARE(a,b) do { \
    trace=(Trace){0}; unsigned original=(a); Trace saved=trace; \
    trace=(Trace){0}; unsigned current=(b); checks++; \
    if (original!=current || memcmp(&saved,&trace,sizeof trace)) { \
        fprintf(stderr,"%d %s check %u failed\n",__LINE__,#b,checks); return 1; \
    } \
} while(0)
#define SLOT(a,b) do { \
    extern int a(int,int,int); extern int b(PcTrigger *,int,int); \
    COMPARE(a(73,p,i),b(&trigger,p,i)); \
} while(0)
#define MASK(a,b) do { \
    extern int a(int,int); extern u32 b(PcTrigger *,u32); \
    COMPARE(a(73,(int)m),b(&trigger,m)); \
} while(0)

int main(void)
{
    for (int p=0;p<2;p++) for (int i=0;i<11;i++)
    for (unsigned owner=0;owner<2;owner++) for (int id=4506;id<=4507;id++) {
        eur_card(p,i,id|(owner<<13));
        Ov002CardWord *card=&gOv002_Duel.players[p].slots[i].card;
        card->id=id;
        card->player=owner;
        unsigned bit=1u<<(16*p+i);
        unsigned patterns[]={0,bit,~bit,~0u,0x055503ab};
        for (int j=0;j<5;j++) {
            response=patterns[j];
            SLOT(eur_deck,Ov002_ReturnSlotToDeck);
            SLOT(eur_hand,Ov002_ReturnSlotToHand);
            SLOT(eur_grave,Ov002_SendSlotToGrave);
            SLOT(eur_tribute,Ov002_TributeSlot);
            SLOT(eur_extra,Ov002_ReturnSlotToDeckBottom);
            SLOT(eur_owner,Ov002_ReturnSlotToOpposingDeck);
            SLOT(eur_fusion,Ov002_DestroySlotToDeckOrExtra);
            SLOT(eur_guard,Ov002_DestroyNegatedSlot);
            for (int d=11;d<=14;d++)
                COMPARE(eur_other(73,p,i,owner,d),Ov002_MoveSlotByEffect(&trigger,p,i,owner,d));
            stack_side=p;
            COMPARE((eur_stack(p,i),0),(Ov002_TributeOwnSlot(p,i),0));
            stack_side=-1;
            for (int k=0;k<5;k++) {
                unsigned m=patterns[k];
                MASK(eur_hands,Ov002_ReturnSlotsToHand);
                MASK(eur_decks,Ov002_ReturnSlotsToDeck);
                MASK(eur_graves,Ov002_SendSlotsToGrave);
                COMPARE(eur_masked(73,(int)m),Ov002_TributeSlots(&trigger,(int)m));
            }
        }
    }
    for (int p=0;p<2;p++) for (int i=11;i<=14;i++)
        SLOT(eur_guard,Ov002_DestroyNegatedSlot);
    printf("slot comparisons=%u\n",checks);
    return 0;
}
