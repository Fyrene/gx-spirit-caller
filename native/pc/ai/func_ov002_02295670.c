#include "../../../src/overlay002/Ov002_AiShouldTributeForHalfAttack.c"

#include "tests.h"

int test_Ov002_AiShouldTributeForHalfAttack(PcAiCard *card, PcAiCard *other)
{
    (void)other;
    return Ov002_AiShouldTributeForHalfAttack((void *)card);
}
