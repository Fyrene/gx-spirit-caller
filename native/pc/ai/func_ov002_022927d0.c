#include "game/ov002_duel.h"

typedef struct { u16 f0; u16 b0 : 1; } Self022927d0;

int Ov002_AiHasNoOwnFaceUpFieldSpell(Self022927d0 *self, int unused1) {
    (void)unused1;
    Ov002Player *row = &gOv002_Duel.players[self->b0 & 1];
    int flag = 0;
    if (row->slots[10].card.id != 0) {
        if (gOv002_Duel.players[self->b0 & 1].slots[10].active != 0)
            flag = 1;
    }
    return flag == 0;
}

#include "tests.h"

int test_Ov002_AiHasNoOwnFaceUpFieldSpell(PcAiCard *card, PcAiCard *other)
{
    (void)other;
    return Ov002_AiHasNoOwnFaceUpFieldSpell((void *)card, 0);
}
