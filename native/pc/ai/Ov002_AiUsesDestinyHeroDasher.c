#include "../../../src/overlay002/Ov002_AiUsesDestinyHeroDasher.c"

#include "tests.h"

int test_Ov002_AiUsesDestinyHeroDasher(PcAiCard *card, PcAiCard *other)
{
    (void)other;
    return Ov002_AiUsesDestinyHeroDasher((void *)card);
}
