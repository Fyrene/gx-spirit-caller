#include "../../../src/overlay002/Ov002_AiUsesCallOfTheMummy.c"

#include "tests.h"

int test_Ov002_AiUsesCallOfTheMummy(PcAiCard *card, PcAiCard *other)
{
    (void)other;
    return Ov002_AiUsesCallOfTheMummy((void *)card, 0);
}
