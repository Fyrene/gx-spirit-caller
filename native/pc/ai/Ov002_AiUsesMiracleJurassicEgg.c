#include "../../../src/overlay002/Ov002_AiUsesMiracleJurassicEgg.c"

#include "tests.h"

int test_Ov002_AiUsesMiracleJurassicEgg(PcAiCard *card, PcAiCard *other)
{
    (void)other;
    return Ov002_AiUsesMiracleJurassicEgg((void *)card, 0);
}
