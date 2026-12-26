#include "../../../src/overlay002/Ov002_AiUsesFakeHero.c"

#include "tests.h"

int test_Ov002_AiUsesFakeHero(PcAiCard *card, PcAiCard *other)
{
    (void)other;
    return Ov002_AiUsesFakeHero((void *)card);
}
