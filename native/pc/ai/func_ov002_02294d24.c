#include "../../../src/overlay002/Ov002_AiHasAtMostSixHandCards.c"

#include "tests.h"

int test_Ov002_AiHasAtMostSixHandCards(PcAiCard *card, PcAiCard *other)
{
    (void)other;
    return Ov002_AiHasAtMostSixHandCards((void *)card);
}
