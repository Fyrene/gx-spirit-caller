#include "game/ov002_duel_bytes.h"
#include "game/ov002_effect.h"
#include "../../../src/overlay002/ov002_core.h"

extern int Ov002_AiPickSlotByScore(int b0, unsigned int mask, int (*callback)(int, int));
extern int Ov002_GetSlotBaseAttack(int a, int b);
extern int Ov002_AiScoreByBaseAttack(int player, int idx);

int Ov002_AiUsesMisfortune(Ov002Effect *self) {
    int p = Ov002_GetFittingSlotsInCurrentMode(self);
    int opponent = 1 - self->player;
    int gateResult = Ov002_AiPickSlotByScore(opponent, p, Ov002_AiScoreByBaseAttack);

    if (gateResult < 0)
        goto fail;

    opponent = 1 - self->player;
    {
        int result = Ov002_GetSlotBaseAttack(opponent, gateResult);
        int half = result / 2;

        opponent = 1 - self->player;
        if (*(int *)((char *)gOv002_Duel + (opponent & 1) * 0x868) <= result / 2)
            return 1;
        if (half > 1000)
            return 1;
    }
fail:
    return 0;
}

#include "tests.h"

int test_Ov002_AiUsesMisfortune(PcAiCard *card, PcAiCard *other)
{
    (void)other;
    return Ov002_AiUsesMisfortune((void *)card);
}
