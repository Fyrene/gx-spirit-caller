#include "../../../src/overlay002/Ov002_AiUsesMetamorphosis.c"

#include "tests.h"

int test_Ov002_AiUsesMetamorphosis(PcAiCard *card, PcAiCard *other)
{
    (void)other;
    return Ov002_AiUsesMetamorphosis((void *)card);
}
