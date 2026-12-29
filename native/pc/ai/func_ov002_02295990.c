#include "../../../src/overlay002/Ov002_AiChooseDifferentEffectMonster.c"

#include "tests.h"

int test_Ov002_AiChooseDifferentEffectMonster(PcAiCard *card, PcAiCard *other)
{
    (void)other;
    return Ov002_AiChooseDifferentEffectMonster((void *)card);
}
