#include "../../../src/overlay002/Ov002_AiIsOpposingDirectAttackOrEnd.c"

#include "tests.h"

int test_Ov002_AiIsOpposingDirectAttackOrEnd(PcAiCard *card, PcAiCard *other)
{
    (void)other;
    return Ov002_AiIsOpposingDirectAttackOrEnd((void *)card);
}
