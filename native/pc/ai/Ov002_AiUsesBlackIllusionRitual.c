#include "../../../src/overlay002/Ov002_AiUsesBlackIllusionRitual.c"

#include "tests.h"

int test_Ov002_AiUsesBlackIllusionRitual(PcAiCard *card, PcAiCard *other)
{
    (void)other;
    return Ov002_AiUsesBlackIllusionRitual((void *)card);
}
