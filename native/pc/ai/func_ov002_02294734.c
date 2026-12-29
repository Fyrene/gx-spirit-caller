#include "../../../src/overlay002/Ov002_AiShouldReplaceHand.c"

#include "tests.h"

int test_Ov002_AiShouldReplaceHand(PcAiCard *card, PcAiCard *other)
{
    (void)other;
    return Ov002_AiShouldReplaceHand((void *)card);
}
