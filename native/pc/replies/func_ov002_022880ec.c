#include "../../../src/overlay002/Ov002_AiShouldDiscardForRemoval.c"

#include "tests.h"

int test_Ov002_AiShouldDiscardForRemoval(PcAiCard *card, PcAiCard *other)
{
    (void)other;
    return Ov002_AiShouldDiscardForRemoval((void *)card);
}
