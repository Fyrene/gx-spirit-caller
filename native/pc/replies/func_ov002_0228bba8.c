#include "game/ov002_effect.h"
#include "../../../src/overlay002/ov002_core.h"

extern void Ov002_ComputeEffectLifePointChanges(void *a, int *out);

int Ov002_AiWouldLinkLowerOwnLife(Ov002Effect *self, void *arg1)
{
    int buf[2];
    int bit0;

    if (arg1 == 0)
        return 0;
    Ov002_ComputeEffectLifePointChanges(arg1, buf);
    bit0 = self->player;
    return buf[bit0] < 0;
}

#include "tests.h"

int test_Ov002_AiWouldLinkLowerOwnLife(PcAiCard *card, PcAiCard *other)
{
    return Ov002_AiWouldLinkLowerOwnLife((void *)card, other);
}
