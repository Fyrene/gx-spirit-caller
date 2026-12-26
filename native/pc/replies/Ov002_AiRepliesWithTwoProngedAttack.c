#include "../../../src/overlay002/Ov002_AiRepliesWithTwoProngedAttack.c"

#include "tests.h"

int test_Ov002_AiRepliesWithTwoProngedAttack(PcAiCard *card, PcAiCard *other)
{
    (void)other;
    return Ov002_AiRepliesWithTwoProngedAttack((void *)card);
}
