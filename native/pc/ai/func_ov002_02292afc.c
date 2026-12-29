#include "../../../src/overlay002/Ov002_AiShouldRemoveSelectedMonster.c"

#include "tests.h"

int test_Ov002_AiShouldRemoveSelectedMonster(PcAiCard *card, PcAiCard *other)
{
    (void)other;
    return Ov002_AiShouldRemoveSelectedMonster((void *)card);
}
