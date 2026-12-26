#include "../../../src/overlay002/Ov002_AiUsesInsectBarrier.c"

#include "tests.h"

int test_Ov002_AiUsesInsectBarrier(PcAiCard *card, PcAiCard *other)
{
    (void)other;
    return Ov002_AiUsesInsectBarrier((void *)card, 0);
}
