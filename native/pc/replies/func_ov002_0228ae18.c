#include "game/ov002_effect.h"
#include "../../../src/overlay002/ov002_core.h"

extern int Ov002_IsAlternateEffectTarget(void *arg1, int a, int idx);

int Ov002_AiCanRedirectFromOwnSide(Ov002Effect *self, void *arg1) {
    if (arg1 == 0)
        return 0;
    if (self->player != (Ov002_GetTargetSlot(arg1, 0) & 0xff))
        return 0;
    int i;
    for (i = 0; i <= 10; i++) {
        if (Ov002_IsAlternateEffectTarget(arg1, 1 - self->player, i) != 0)
            return 1;
    }
    return 0;
}

#include "tests.h"

int test_Ov002_AiCanRedirectFromOwnSide(PcAiCard *card, PcAiCard *other)
{
    return Ov002_AiCanRedirectFromOwnSide((void *)card, other);
}
