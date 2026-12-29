#include "../../../src/overlay002/Ov002_AiShouldEquipOpposingMonster.c"

#include "tests.h"

int test_Ov002_AiShouldEquipOpposingMonster(PcAiCard *card, PcAiCard *other)
{
    (void)other;
    return Ov002_AiShouldEquipOpposingMonster((void *)card);
}
