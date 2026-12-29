#include "../../../src/overlay002/Ov002_AiShouldResetFlipMonster.c"

#include "tests.h"

int test_Ov002_AiShouldResetFlipMonster(PcAiCard *card, PcAiCard *other)
{
    (void)other;
    return Ov002_AiShouldResetFlipMonster((void *)card);
}
