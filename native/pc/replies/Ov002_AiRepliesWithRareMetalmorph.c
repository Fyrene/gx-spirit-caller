#include "../../../src/overlay002/Ov002_AiRepliesWithRareMetalmorph.c"

#include "tests.h"

int test_Ov002_AiRepliesWithRareMetalmorph(PcAiCard *card, PcAiCard *other)
{
    return Ov002_AiRepliesWithRareMetalmorph((void *)card, (void *)other);
}
