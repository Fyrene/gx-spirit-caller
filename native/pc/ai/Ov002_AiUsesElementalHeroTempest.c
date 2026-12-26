#include "../../../src/overlay002/Ov002_AiUsesElementalHeroTempest.c"

#include "tests.h"

int test_Ov002_AiUsesElementalHeroTempest(PcAiCard *card, PcAiCard *other)
{
    (void)other;
    return Ov002_AiUsesElementalHeroTempest((void *)card);
}
