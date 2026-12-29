#include "../../../src/overlay002/Ov002_AiHasNoOwnSummonEvent.c"

#include "tests.h"

int test_Ov002_AiHasNoOwnSummonEvent(PcAiCard *card, PcAiCard *other)
{
    (void)other;
    return Ov002_AiHasNoOwnSummonEvent((void *)card);
}
