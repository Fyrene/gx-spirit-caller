#include "../battle/ai.h"
#include "tests.h"
#include "predicates.h"

int Ov002_AiUsesShiftingShadows(PcAiCard *self, int arg)
{
    if (self->mode == 0) return Ov002_AiAcceptsFieldDuplicate(self, arg);
    const Ov002Slot *cards = gOv002_Duel.players[self->side].slots;
    for (int i = 0; i < 5; ++i) {
        if (cards[i].card.id && !cards[i].active && ((cards[i].flags >> 8) & 1))
            return 1;
    }
    return 0;
}

int test_Ov002_AiUsesShiftingShadows(PcAiCard *card, PcAiCard *other)
{
    (void)other;
    return Ov002_AiUsesShiftingShadows(card, 0);
}
