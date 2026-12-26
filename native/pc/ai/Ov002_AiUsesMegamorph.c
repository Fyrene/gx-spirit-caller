#include "../../../src/overlay002/Ov002_AiUsesMegamorph.c"

#include "tests.h"

int test_Ov002_AiUsesMegamorph(PcAiCard *card, PcAiCard *other)
{
    (void)other;
    return Ov002_AiUsesMegamorph((void *)card);
}
