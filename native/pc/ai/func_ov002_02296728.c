#include "../../../src/overlay002/Ov002_AiOpponentHasMonsters.c"

#include "tests.h"

int test_Ov002_AiOpponentHasMonsters(PcAiCard *card, PcAiCard *other)
{
    (void)other;
    return Ov002_AiOpponentHasMonsters((void *)card);
}
