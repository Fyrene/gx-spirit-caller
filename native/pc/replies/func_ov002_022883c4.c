#include "../../../src/overlay002/Ov002_AiCanDiscardToHitMoreOpposingSlots.c"

#include "tests.h"

int test_Ov002_AiCanDiscardToHitMoreOpposingSlots(PcAiCard *card, PcAiCard *other)
{
    (void)other;
    return Ov002_AiCanDiscardToHitMoreOpposingSlots((void *)card);
}
