#include "../../../src/overlay002/Ov002_AiHasFlipTargetAfterPlacement.c"

#include "tests.h"

int test_Ov002_AiHasFlipTargetAfterPlacement(PcAiCard *card, PcAiCard *other)
{
    (void)other;
    return Ov002_AiHasFlipTargetAfterPlacement((void *)card);
}
