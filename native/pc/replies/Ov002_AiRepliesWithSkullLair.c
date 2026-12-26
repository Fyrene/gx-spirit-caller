#include "../../../src/overlay002/Ov002_AiRepliesWithSkullLair.c"

#include "tests.h"

int test_Ov002_AiRepliesWithSkullLair(PcAiCard *card, PcAiCard *other)
{
    (void)other;
    return Ov002_AiRepliesWithSkullLair((void *)card);
}
