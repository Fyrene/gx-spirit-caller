/* Ov002_FitsSlotTributeOrDestroyByTributeId: dispatch on header field [+0xa].
 *   == 0x1706 -> tail 021e99a4
 *   == 0x1709 -> tail 021eb964
 *   else      -> tail 021ea390
 * All three are void tail-calls taking the same args (self,player,idx in r0-r2,
 * untouched). The 0x1709 case is encoded as 0x1706+3 in the orig. */

struct self_t021efd38 { char _pad[10]; unsigned short fA; };

extern int Ov002_FitsSlotDestroyMonsterTarget(struct self_t021efd38 *self, int player, int idx);
extern int Ov002_FitsSlotDestroyOtherSpellTrap(struct self_t021efd38 *self, int player, int idx);
extern int Ov002_FitsSlotTributeByStats(struct self_t021efd38 *self, int player, int idx);

int Ov002_FitsSlotTributeOrDestroyByTributeId(struct self_t021efd38 *self, int player, int idx) {
    switch (self->fA) {
    case 0x1706:
        return Ov002_FitsSlotDestroyMonsterTarget(self, player, idx);
    case 0x1709:
        return Ov002_FitsSlotDestroyOtherSpellTrap(self, player, idx);
    default:
        return Ov002_FitsSlotTributeByStats(self, player, idx);
    }
}

#include "fits.h"

int fit_func_ov002_021efd38(void *card, int side, int slot)
{
    return Ov002_FitsSlotTributeOrDestroyByTributeId(card, side, slot);
}
