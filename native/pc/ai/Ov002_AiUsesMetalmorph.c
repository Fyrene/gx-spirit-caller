#include "../../../src/overlay002/Ov002_AiUsesMetalmorph.c"

#include "tests.h"

int test_Ov002_AiUsesMetalmorph(PcAiCard *card, PcAiCard *other)
{
    (void)other;
    return Ov002_AiUsesMetalmorph((void *)card);
}
