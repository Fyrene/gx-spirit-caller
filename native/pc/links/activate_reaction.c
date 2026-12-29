#include "list_owner.h"
#include "effects/effects.h"
#include <stdlib.h>

extern void Ov002_QueuePackedEffect(int, u32, int, u32);
_Static_assert(offsetof(LegacyEvents, reactions.count) == 0x5d4, "reaction count");

/* EUR 021e311c and 021e3354 differ in insertion mode and previous
 * trigger. Even a null previous trigger can be a secondary insertion. */
static u32 encode(const PcTrigger *card, unsigned kind) {
    return ((u32)card->side << 31) | (kind << 25) | (card->flag14 << 24) | (card->mode << 21) |
           (card->slot << 16) | card->id;
}
static void activate(int secondary, u32 packed, int index, void *previous) {
    PcTrigger card = {0};
    card.side = packed >> 31;
    card.flag14 = packed >> 24;
    card.mode = packed >> 21;
    card.slot = packed >> 16;
    card.copy = index;
    card.id = packed;
    PcReactions *r = &gOv002_Chain.reactions;
    if (r->count > REACTION_LIMIT)
        abort();
    for (unsigned i = 0; i < r->count; i++) {
        card.kind = r->kind[i];
        card.value = r->value[i];
        if (Ov002_CanActivateEffect(&card, previous)) {
            Ov002_QueuePackedEffect(secondary, encode(&card, card.kind), index, card.value);
            return;
        }
    }
    Ov002_QueuePackedEffect(secondary, encode(&card, 0), index, 0);
}
void Ov002_QueueEffectForEvent(u32 packed, int index) { activate(0, packed, index, NULL); }
void Ov002_AppendChainReply(u32 packed, int index, void *previous) {
    activate(1, packed, index, previous);
}
