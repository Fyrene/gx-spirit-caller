#include "../../../src/overlay002/Ov002_AiUsesEarthquake.c"

#include "tests.h"

int test_Ov002_AiUsesEarthquake(PcAiCard *card, PcAiCard *other)
{
    (void)other;
    return Ov002_AiUsesEarthquake((void *)card);
}
