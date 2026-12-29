#include "../../../src/overlay002/Ov002_AiHasPriorityOpposingBackRow.c"

#include "tests.h"

int test_Ov002_AiHasPriorityOpposingBackRow(PcAiCard *card, PcAiCard *other)
{
    (void)other;
    return Ov002_AiHasPriorityOpposingBackRow((void *)card);
}
