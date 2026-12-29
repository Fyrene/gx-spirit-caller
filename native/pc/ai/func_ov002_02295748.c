#include "../../../src/overlay002/Ov002_AiShouldTributeForFixedDamage.c"

#include "tests.h"

int test_Ov002_AiShouldTributeForFixedDamage(PcAiCard *card, PcAiCard *other)
{
    (void)other;
    return Ov002_AiShouldTributeForFixedDamage((void *)card);
}
