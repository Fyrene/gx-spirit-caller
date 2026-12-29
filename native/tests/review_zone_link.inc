#undef NDEBUG
#include <assert.h>
#include <stdio.h>
#include "battle/target.h"
#include "links/slot_selection.h"
#include "list_owner.h"
extern int gOv002_PlayerTypes[];
extern int Ov002_GetSelectionActionMask(int,int,unsigned);
#define d gOv002_Duel
/* DECLARATIONS */
/* Observe the context passed to the action layer. The production resolver
 * remains linked. Do not execute predicates while checking identity. */
#include "main_phase.h"
static ZoneContext passed;
static int observe_zone(int player,int area,unsigned index,const ZoneContext *ctx){
    (void)player;(void)area;(void)index;
    passed=*ctx;
    return 17;
}
#define pc_zone_actions observe_zone
#define Ov002_GetSelectionActionMask inspect_zone
#include "zone_context.c"
#undef Ov002_GetSelectionActionMask
#undef pc_zone_actions
static int bindings,contexts;
static void check_slot(int ref,PcFit *filter){
    assert(pc_slot_filter(ref)==filter);
    for(int p=0;p<2;p++)for(int k=8;k<=10;k+=2){
        gOv002_PlayerTypes[p]=0;
        d.actionRunning=d.selectionDone=1;
        d.selectionFilter=0;
        (k==8?Ov002_StartSlotSelection:Ov002_StartKind10SlotSelection)(p,0x1234,filter);
        assert(d.selectionKind==k && d.selectionFilter==ref);
        assert(!d.actionRunning && !d.selectionDone && d.selectionPlayer==p && d.selectionCard==0x1234);
        d.selectionActive=1;
        for(int i=31;i<48;i++){
            PcTrigger *owner=&gOv002_Chain.entries[i];
            PcTrigger *old=pc_swap_list_owner(owner);
            for(int j=0;j<=11;j++){
                assert(inspect_zone(1-p,5,j)==17);
                assert(!passed.previous && !passed.filter);
                assert(passed.source==(j<=5?owner:NULL));
                assert(passed.slot_filter==(j<=5?filter:NULL));
                contexts++;
            }
            assert(pc_swap_list_owner(old)==owner);
        }
    }
    bindings++;
}
static void check_target(int kind,int ref,TargetFilter filter){
    assert(pc_battle_target_filter(kind,ref)==filter);
    d.selectionActive=1;d.selectionKind=kind;d.selectionFilter=ref;
    for(int p=0;p<2;p++)for(int j=0;j<12;j++){
        d.players[p].handCount=8;
        assert(inspect_zone(p,11,j)==17);
        assert(!passed.previous && !passed.source && !passed.slot_filter);
        assert(passed.filter==(j<8?filter:NULL));
        contexts++;
    }
    bindings++;
}
int main(void){
    /* CHECKS */
    int count=0;
    PcTrigger *records=gOv002_Chain.entries;
    d.selectionActive=1;
    for(int depth=0;depth<=16;depth++)for(int side=0;side<2;side++){
        PcTrigger *owner=&records[31+depth];
        *owner=(PcTrigger){.side=side,.target_base=1,.target_slots={(1-side)|(7<<8)}};
        PcTrigger *outer=pc_swap_list_owner(owner);
        for(int p=0;p<2;p++){
            d.players[p].handCount=3;
            d.selectionKind=7;d.selectionFilter=0x02216530;
            for(int i=0;i<5;i++){
                assert(Ov002_GetSelectionActionMask(p,11,i)==(p!=side && i<3?0x800:0));
                count++;
            }
            for(int k=8;k<=10;k+=2){
                (k==8?Ov002_StartSlotSelection:Ov002_StartKind10SlotSelection)(side,0x1234,Ov002_FitsUnusedOpponentSpellZone);
                for(int slot=0;slot<=10;slot++)for(int full=0;full<=1;full++){
                    d.players[p].slots[slot].card.id=full?0x1234:0;
                    d.unk1d80=17;
                    int allowed=p!=side && slot>=5 && slot<10 && slot!=7 && !full;
                    int value=Ov002_GetSelectionActionMask(p,0,slot);
                    assert(value==(allowed?0x800:0) && d.unk1d80==(allowed?17:9));
                    d.players[p].slots[slot].card.id=0;
                    count++;
                }
            }
        }
        assert(pc_swap_list_owner(outer)==owner);
    }
    assert(bindings==77 && count==3332 && contexts==30*4*17*12+47*2*12);
    printf("zone bindings %d linked owner checks %d\n",bindings,count);
}
