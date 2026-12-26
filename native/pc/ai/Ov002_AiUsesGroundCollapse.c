#include "../../../src/overlay002/Ov002_AiUsesGroundCollapse.c"

#include "tests.h"

int test_Ov002_AiUsesGroundCollapse(PcAiCard *card, PcAiCard *other)
{
    (void)other;
    return Ov002_AiUsesGroundCollapse((void *)card);
}
