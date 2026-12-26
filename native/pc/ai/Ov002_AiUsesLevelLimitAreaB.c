#include "../../../src/overlay002/Ov002_AiUsesLevelLimitAreaB.c"

#include "tests.h"

int test_Ov002_AiUsesLevelLimitAreaB(PcAiCard *card, PcAiCard *other)
{
    (void)other;
    return Ov002_AiUsesLevelLimitAreaB((void *)card, 0);
}
