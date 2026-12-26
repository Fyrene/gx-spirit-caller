#include "../../../src/overlay002/Ov002_AiUsesMirageOfNightmare.c"

#include "tests.h"

int test_Ov002_AiUsesMirageOfNightmare(PcAiCard *card, PcAiCard *other)
{
    (void)other;
    return Ov002_AiUsesMirageOfNightmare((void *)card);
}
