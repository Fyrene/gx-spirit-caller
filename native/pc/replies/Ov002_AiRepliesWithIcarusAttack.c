#include "../../../src/overlay002/Ov002_AiRepliesWithIcarusAttack.c"

#include "tests.h"

int test_Ov002_AiRepliesWithIcarusAttack(PcAiCard *card, PcAiCard *other)
{
    (void)other;
    return Ov002_AiRepliesWithIcarusAttack((void *)card);
}
