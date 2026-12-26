#include "../../../src/overlay002/Ov002_AiUsesArmedDragonLV5.c"

#include "tests.h"

int test_Ov002_AiUsesArmedDragonLV5(PcAiCard *card, PcAiCard *other)
{
    (void)other;
    return Ov002_AiUsesArmedDragonLV5((void *)card);
}
