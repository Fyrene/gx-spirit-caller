#include "../../../src/overlay002/Ov002_AiUsesDarkScorpionCombination.c"

#include "tests.h"

int test_Ov002_AiUsesDarkScorpionCombination(PcAiCard *card, PcAiCard *other)
{
    (void)other;
    return Ov002_AiUsesDarkScorpionCombination((void *)card);
}
