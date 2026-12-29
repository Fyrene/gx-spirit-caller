struct Self { unsigned short f0; unsigned short player:1; unsigned short slot:5; unsigned short rest:10; };
extern int Ov002_GetSlotCounterBelowLimit(int player, int idx);
extern int Ov002_CanSpecialSummon(int a);
extern int Ov002_IsSummonTypeAndAttributeAllowed(int arg0, int arg1);
extern int Ov002_CanTribute(int self, int player, int slot);
extern int Ov002_CountFreeMonsterZonesFor(void *unused_a, int b);
extern int Ov002_IsZoneUsable(int player, int slot);
int Ov002_CanActivateTributeForCounterBasedSummon(struct Self *self) {
    int limit = Ov002_GetSlotCounterBelowLimit(self->player, self->slot);
    int value;
    if (limit == 0) return 0;
    if (Ov002_CanSpecialSummon(self->player) == 0) return 0;
    if (Ov002_IsSummonTypeAndAttributeAllowed(self->player, 0x1813) == 0) return 0;
    if (Ov002_CanTribute(self->player, self->player, self->slot) == 0) return 0;
    value = Ov002_CountFreeMonsterZonesFor(self, self->player);
    return limit <= value + Ov002_IsZoneUsable(self->player, self->slot);
}

#include "checks.h"

int check_Ov002_CanActivateTributeForCounterBasedSummon(void *card, void *context)
{
    (void)context;
    return Ov002_CanActivateTributeForCounterBasedSummon(card);
}
