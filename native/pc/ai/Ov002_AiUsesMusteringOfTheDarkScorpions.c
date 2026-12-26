#include "../../../src/overlay002/Ov002_AiUsesMusteringOfTheDarkScorpions.c"

#include "tests.h"

int test_Ov002_AiUsesMusteringOfTheDarkScorpions(PcAiCard *card, PcAiCard *other)
{
    (void)other;
    return Ov002_AiUsesMusteringOfTheDarkScorpions((void *)card);
}
