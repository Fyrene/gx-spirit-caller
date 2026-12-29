#include "../../../src/overlay002/Ov002_AiShouldClearOpposingMonsters.c"

#include "tests.h"

int test_Ov002_AiShouldClearOpposingMonsters(PcAiCard *card, PcAiCard *other)
{
    (void)other;
    return Ov002_AiShouldClearOpposingMonsters((void *)card);
}
