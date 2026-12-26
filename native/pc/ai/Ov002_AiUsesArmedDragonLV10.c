#include "../../../src/overlay002/Ov002_AiUsesArmedDragonLV10.c"

#include "tests.h"

int test_Ov002_AiUsesArmedDragonLV10(PcAiCard *card, PcAiCard *other)
{
    (void)other;
    return Ov002_AiUsesArmedDragonLV10((void *)card);
}
