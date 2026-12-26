#include "links/trigger_actions.h"
#include "list_owner.h"
#include <stdlib.h>
extern int Ov002_QueueLoseLifePointsByEffect(int, int, int, int);
extern void func_ov002_0226ad5c(int, int, int, int);

/* The responding effect and its owner are the next trigger, not
 * additional fields at the end of the current 24-byte record. */
int Ov002_DealEffectDamage(PcTrigger *card, int side, int amount) {
    if (card->flag5) {
        if (card == &data_ov002_022ce288.entries[47])
            abort();
        const PcTrigger *reply = card + 1;
        switch (reply->id) {
        case 0x156e:
            if (side == reply->side) {
                card->flag5 = 0;
                return Ov002_DealEffectDamage(card, 1 - side, amount);
            }
            break;
        case 0x15a7:
            if (side == reply->side)
                return Ov002_DealEffectDamage(card, 1 - side, amount);
            break;
        case 0x15ab:
            if (side == reply->side) {
                func_ov002_0226ad5c(1 - side, 1, 0, (1 - side) != card->side);
                return 0;
            }
            break;
        case 0x198f:
            return 0;
        }
    }
    return Ov002_QueueLoseLifePointsByEffect(side, amount, side != (card->side ^ card->flag14), card->id);
}
