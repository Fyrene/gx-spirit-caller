#include "../../../src/overlay002/Ov002_AiUsesMultiplicationOfAnts.c"

#include "tests.h"

int test_Ov002_AiUsesMultiplicationOfAnts(PcAiCard *card, PcAiCard *other)
{
    (void)other;
    return Ov002_AiUsesMultiplicationOfAnts((void *)card);
}
