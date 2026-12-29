#include "../../../src/overlay002/Ov002_AiShouldClearOnSummon.c"

#include "tests.h"

int test_Ov002_AiShouldClearOnSummon(PcAiCard *card, PcAiCard *other)
{
    (void)other;
    return Ov002_AiShouldClearOnSummon((void *)card);
}
