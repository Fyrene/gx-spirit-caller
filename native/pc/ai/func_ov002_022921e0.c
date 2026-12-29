#include "../../../src/overlay002/Ov002_AiHasFaceDownFlipMonster.c"

#include "tests.h"

int test_Ov002_AiHasFaceDownFlipMonster(PcAiCard *card, PcAiCard *other)
{
    (void)other;
    return Ov002_AiHasFaceDownFlipMonster((void *)card);
}
