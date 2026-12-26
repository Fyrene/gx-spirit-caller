#include "../../../src/overlay002/Ov002_AiUsesLevelUp.c"

#include "tests.h"

int test_Ov002_AiUsesLevelUp(PcAiCard *card, PcAiCard *other)
{
    (void)other;
    return Ov002_AiUsesLevelUp((void *)card);
}
