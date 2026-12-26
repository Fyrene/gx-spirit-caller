#include "../../../src/overlay002/Ov002_AiUsesInfiniteCards.c"

#include "tests.h"

int test_Ov002_AiUsesInfiniteCards(PcAiCard *card, PcAiCard *other)
{
    (void)other;
    return Ov002_AiUsesInfiniteCards((void *)card, 0);
}
