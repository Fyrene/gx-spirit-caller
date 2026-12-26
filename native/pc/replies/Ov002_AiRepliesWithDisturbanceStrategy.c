#include "../../../src/overlay002/Ov002_AiRepliesWithDisturbanceStrategy.c"

#include "tests.h"

int test_Ov002_AiRepliesWithDisturbanceStrategy(PcAiCard *card, PcAiCard *other)
{
    (void)other;
    return Ov002_AiRepliesWithDisturbanceStrategy((void *)card);
}
