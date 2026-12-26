#include "../../../src/overlay002/Ov002_AiUsesThunderCrash.c"

#include "tests.h"

int test_Ov002_AiUsesThunderCrash(PcAiCard *card, PcAiCard *other)
{
    (void)other;
    return Ov002_AiUsesThunderCrash((void *)card);
}
