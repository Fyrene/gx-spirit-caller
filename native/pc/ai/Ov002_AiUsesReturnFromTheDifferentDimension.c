#include "../../../src/overlay002/Ov002_AiUsesReturnFromTheDifferentDimension.c"

#include "tests.h"

int test_Ov002_AiUsesReturnFromTheDifferentDimension(PcAiCard *card, PcAiCard *other)
{
    (void)other;
    return Ov002_AiUsesReturnFromTheDifferentDimension((void *)card, 0);
}
