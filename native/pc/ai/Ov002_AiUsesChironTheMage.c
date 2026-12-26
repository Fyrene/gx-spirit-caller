#include "../../../src/overlay002/Ov002_AiUsesChironTheMage.c"

#include "tests.h"

int test_Ov002_AiUsesChironTheMage(PcAiCard *card, PcAiCard *other)
{
    (void)other;
    return Ov002_AiUsesChironTheMage((void *)card);
}
