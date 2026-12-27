#include "duel_trigger.h"
#include <stddef.h>

/* EUR 0220cf60 reads one word of the current trigger. A host pointer
 * here would read the beginning of the next trigger on x64. */
_Static_assert(offsetof(PcTrigger,value)==20 && sizeof(PcTrigger)==24,
               "EUR activation record");

extern u32 gOv002_Battle;

extern int Ov002_CountMonsters(int side);
extern int Ov002_CountFittingSlots(void *p);

int Ov002_CanActivateSupercharge(PcTrigger *p) {
    if (p->kind != 0x12)
        return 0;
    if (p->value == 0)
        return 0;
    if (gOv002_Battle != 1u - p->side)
        return 0;
    if (data_ov002_022cf16c.players[p->side & 1].deckCount < 2)
        return 0;
    if (Ov002_CountMonsters(p->side) != 0) {
        int a = Ov002_CountMonsters(p->side);
        if (a == Ov002_CountFittingSlots(p))
            return 2;
    }
    return 0;
}

#include "checks.h"

int check_Ov002_CanActivateSupercharge(void *card, void *context)
{
    (void)context;
    return Ov002_CanActivateSupercharge(card);
}
