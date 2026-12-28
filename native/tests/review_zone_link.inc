#undef NDEBUG
#include <assert.h>
#include <stdio.h>
#include "battle/target.h"
#include "links/slot_selection.h"
#include "list_owner.h"
extern int data_ov002_022cd744[];
extern int func_ov002_02259420(int,int,unsigned);
#define d data_ov002_022cf16c
/* DECLARATIONS */
static int bindings;
static void check_slot(int ref,PcFit *filter){
    assert(pc_slot_filter(ref)==filter);
    for(int p=0;p<2;p++)for(int k=8;k<=10;k+=2){
        data_ov002_022cd744[p]=0;
        d.actionRunning=d.selectionDone=1;
        d.selectionFilter=0;
        (k==8?Ov002_StartSlotSelection:func_ov002_022593a8)(p,0x1234,filter);
        assert(d.selectionKind==k && d.selectionFilter==ref);
        assert(!d.actionRunning && !d.selectionDone && d.selectionPlayer==p && d.selectionCard==0x1234);
    }
    bindings++;
}
static void check_target(int kind,int ref,TargetFilter filter){
    assert(pc_battle_target_filter(kind,ref)==filter);
    bindings++;
}
int main(void){
    /* CHECKS */
    int count=0;
    PcTrigger *records=data_ov002_022ce288.entries;
    d.selectionActive=1;
    for(int depth=0;depth<=16;depth++)for(int side=0;side<2;side++){
        PcTrigger *owner=&records[31+depth];
        *owner=(PcTrigger){.side=side,.target_base=1,.target_slots={(1-side)|(7<<8)}};
        PcTrigger *outer=pc_swap_list_owner(owner);
        for(int p=0;p<2;p++){
            d.players[p].handCount=3;
            d.selectionKind=7;d.selectionFilter=0x02216530;
            for(int i=0;i<5;i++){
                assert(func_ov002_02259420(p,11,i)==(p!=side && i<3?0x800:0));
                count++;
            }
            for(int k=8;k<=10;k+=2){
                (k==8?Ov002_StartSlotSelection:func_ov002_022593a8)(side,0x1234,func_ov002_02244b08);
                for(int slot=0;slot<=10;slot++)for(int full=0;full<=1;full++){
                    d.players[p].slots[slot].card.id=full?0x1234:0;
                    d.unk1d80=17;
                    int allowed=p!=side && slot>=5 && slot<10 && slot!=7 && !full;
                    int value=func_ov002_02259420(p,0,slot);
                    assert(value==(allowed?0x800:0) && d.unk1d80==(allowed?17:9));
                    d.players[p].slots[slot].card.id=0;
                    count++;
                }
            }
        }
        assert(pc_swap_list_owner(outer)==owner);
    }
    assert(bindings==77 && count==3332);
    printf("zone bindings %d linked owner checks %d\n",bindings,count);
}
