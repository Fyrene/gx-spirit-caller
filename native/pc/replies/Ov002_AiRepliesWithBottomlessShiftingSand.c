#include "../../../src/overlay002/Ov002_AiRepliesWithBottomlessShiftingSand.c"

#include "tests.h"

int test_Ov002_AiRepliesWithBottomlessShiftingSand(PcAiCard *card, PcAiCard *other)
{
    (void)other;
    return Ov002_AiRepliesWithBottomlessShiftingSand((void *)card);
}
