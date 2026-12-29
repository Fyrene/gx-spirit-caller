#include "../../../src/overlay002/Ov002_AiShouldRevealSetMonsters.c"

#include "tests.h"

int test_Ov002_AiShouldRevealSetMonsters(PcAiCard *card, PcAiCard *other)
{
    (void)other;
    return Ov002_AiShouldRevealSetMonsters((void *)card);
}
