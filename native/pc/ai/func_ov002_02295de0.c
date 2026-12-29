#include "../../../src/overlay002/Ov002_AiUsesDestroyFittingSlots.c"

#include "tests.h"

int test_Ov002_AiUsesDestroyFittingSlots(PcAiCard *card, PcAiCard *other)
{
    (void)other;
    return Ov002_AiUsesDestroyFittingSlots((void *)card);
}
