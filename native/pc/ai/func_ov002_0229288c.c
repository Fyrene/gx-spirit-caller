#include "../../../src/overlay002/Ov002_AiUsesALegendaryOcean.c"

#include "tests.h"

int test_Ov002_AiUsesALegendaryOcean(PcAiCard *card, PcAiCard *other)
{
    (void)other;
    return Ov002_AiUsesALegendaryOcean((void *)card, 0);
}
