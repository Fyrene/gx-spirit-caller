#include "../../../src/overlay002/Ov002_AiUsesHeartOfClearWater.c"

#include "tests.h"

int test_Ov002_AiUsesHeartOfClearWater(PcAiCard *card, PcAiCard *other)
{
    (void)other;
    return Ov002_AiUsesHeartOfClearWater((void *)card, 0);
}
