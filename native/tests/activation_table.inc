#include "list_owner.h"
#include "card_genre.h"

static int activation_table_check(Ov002Duel *duel, LegacyEvents *events)
{
    PcTrigger outer = {0}, context = {.id=0x132e};
    PcTrigger *before = pc_swap_list_owner(&outer);
    for (int side=0; side<2; ++side) {
        Ov002Slot *slot = &duel->players[side].slots[4];
        PcTrigger card = {.id=0x130f,.side=side,.mode=1};
        /* Return value 2 bypasses the target search. */
        VERIFY(!Ov002_CountFittingSlots(&card));
        VERIFY(Ov002_CanActivateEffect(&card,NULL));
        card.id=0x14b4;
        VERIFY(!Ov002_CanActivateEffect(&card,NULL));
        slot->card.id=4000;
        VERIFY(Ov002_CanActivateEffect(&card,NULL));
        VERIFY(Ov002_CountFittingSlotsOf(&card,side)==1);
        VERIFY(Ov002_CountFittingSlotsOf(&card,1-side)==0);
        VERIFY(Ov002_GetFittingSlots(&card)==(16<<(side*16)));
        VERIFY(Ov002_GetFittingSlotsInCurrentMode(&card)==(16<<(side*16)));
        VERIFY(Ov002_EffectFitsSlot(&card,side,4));
        slot->flags=4;
        VERIFY(!Ov002_EffectStillFitsSlot(&card,side,4) && !events->fit_flag);
        VERIFY(!Ov002_CanActivateEffect(&card,NULL));
        slot->flags=0;
        slot->active=1;
        VERIFY(!Ov002_EffectFitsSlot(&card,side,4));
        card=(PcTrigger){.id=0x19b7,.side=side,.slot=4,.copy=7};
        VERIFY(!Ov002_CanActivateEffect(&card,NULL));
        VERIFY(!Ov002_CanActivateEffect(&card,&context));
        slot->serial=1;
        context=(PcTrigger){.id=0x147e,.target_count=1};
        VERIFY((uintptr_t)&context>UINT32_MAX);
        VERIFY(!Ov002_CanActivateEffect(&card,&context));
        context.target_slots[0]=7<<5;
        VERIFY(Ov002_CanActivateEffect(&card,&context));
        VERIFY(pc_list_owner()==&outer);
        *slot=(Ov002Slot){0};
    }
    PcTrigger card={.id=0x1435};
    VERIFY(!Ov002_CanActivateEffect(&card,NULL));
    card.id=0x1af8;
    VERIFY(!Ov002_CanActivateEffect(&card,NULL));
    events->depth=2;
    events->entries[32].id=1;
    events->entries[33].id=2;
    VERIFY(Ov002_CanActivateEffect(&card,&context));
    events->entries[33].id=1;
    VERIFY(!Ov002_CanActivateEffect(&card,&context));
    events->entries[1].id=0x162b;
    events->entries[0].slot=4;
    VERIFY(!Ov002_GetSpellTrapThreatClass(&events->entries[1]));
    events->entries[0].slot=5;
    VERIFY(Ov002_GetSpellTrapThreatClass(&events->entries[1]));
    memset(events,0,sizeof *events);
    VERIFY(pc_swap_list_owner(before)==&outer);
    return 0;
}
