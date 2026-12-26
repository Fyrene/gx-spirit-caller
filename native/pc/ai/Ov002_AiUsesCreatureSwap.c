#include "../../../src/overlay002/Ov002_AiUsesCreatureSwap.c"

#include "tests.h"

int test_Ov002_AiUsesCreatureSwap(PcAiCard *card, PcAiCard *other)
{
    (void)other;
    return Ov002_AiUsesCreatureSwap((void *)card);
}
