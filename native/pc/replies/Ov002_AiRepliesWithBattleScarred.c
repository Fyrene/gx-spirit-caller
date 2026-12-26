#include "../../../src/overlay002/Ov002_AiRepliesWithBattleScarred.c"

#include "tests.h"

int test_Ov002_AiRepliesWithBattleScarred(PcAiCard *card, PcAiCard *other)
{
    (void)other;
    return Ov002_AiRepliesWithBattleScarred((void *)card);
}
