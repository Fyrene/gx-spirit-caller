/* func_ov002_021efd38: dispatch on header field [+0xa].
 *   == 0x1706 -> tail 021e99a4
 *   == 0x1709 -> tail 021eb964
 *   else      -> tail 021ea390
 * All three are void tail-calls taking the same args (self,player,idx in r0-r2,
 * untouched). The 0x1709 case is encoded as 0x1706+3 in the orig. */

struct self_t021efd38 { char _pad[10]; unsigned short fA; };

extern int func_ov002_021e99a4(struct self_t021efd38 *self, int player, int idx);
extern int func_ov002_021eb964(struct self_t021efd38 *self, int player, int idx);
extern int func_ov002_021ea390(struct self_t021efd38 *self, int player, int idx);

int func_ov002_021efd38(struct self_t021efd38 *self, int player, int idx) {
    switch (self->fA) {
    case 0x1706:
        return func_ov002_021e99a4(self, player, idx);
    case 0x1709:
        return func_ov002_021eb964(self, player, idx);
    default:
        return func_ov002_021ea390(self, player, idx);
    }
}

#include "fits.h"

int fit_func_ov002_021efd38(void *card, int side, int slot)
{
    return func_ov002_021efd38(card, side, slot);
}
