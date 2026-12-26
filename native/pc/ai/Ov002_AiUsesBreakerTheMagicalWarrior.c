#include "../../../src/overlay002/Ov002_AiUsesBreakerTheMagicalWarrior.c"

#include "tests.h"

int test_Ov002_AiUsesBreakerTheMagicalWarrior(PcAiCard *card, PcAiCard *other)
{
    (void)other;
    return Ov002_AiUsesBreakerTheMagicalWarrior((void *)card, 0);
}
