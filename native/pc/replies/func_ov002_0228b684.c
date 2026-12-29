#include "../../../src/overlay002/Ov002_AiShouldRemoveOpposingBackRow.c"

#include "tests.h"

int test_Ov002_AiShouldRemoveOpposingBackRow(PcAiCard *card, PcAiCard *other)
{
    return Ov002_AiShouldRemoveOpposingBackRow((void *)card, (void *)other);
}
