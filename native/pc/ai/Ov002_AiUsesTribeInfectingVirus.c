#include "../../../src/overlay002/Ov002_AiUsesTribeInfectingVirus.c"

#include "tests.h"

int test_Ov002_AiUsesTribeInfectingVirus(PcAiCard *card, PcAiCard *other)
{
    (void)other;
    return Ov002_AiUsesTribeInfectingVirus((void *)card);
}
