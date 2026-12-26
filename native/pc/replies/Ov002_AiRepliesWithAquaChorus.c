#include "../../../src/overlay002/Ov002_AiRepliesWithAquaChorus.c"

#include "tests.h"

int test_Ov002_AiRepliesWithAquaChorus(PcAiCard *card, PcAiCard *other)
{
    (void)other;
    return Ov002_AiRepliesWithAquaChorus((void *)card);
}
