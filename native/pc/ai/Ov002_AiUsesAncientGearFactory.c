#include "../../../src/overlay002/Ov002_AiUsesAncientGearFactory.c"

#include "tests.h"

int test_Ov002_AiUsesAncientGearFactory(PcAiCard *card, PcAiCard *other)
{
    (void)other;
    return Ov002_AiUsesAncientGearFactory((void *)card);
}
