#include "../../../src/overlay002/Ov002_AiShouldChangeEquipState.c"

#include "tests.h"

int test_Ov002_AiShouldChangeEquipState(PcAiCard *card, PcAiCard *other)
{
    (void)other;
    return Ov002_AiShouldChangeEquipState((void *)card);
}
