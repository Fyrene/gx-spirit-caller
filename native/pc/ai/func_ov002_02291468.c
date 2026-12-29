#include "../../../src/overlay002/Ov002_AiUsesGiantTrunade.c"

#include "tests.h"

int test_Ov002_AiUsesGiantTrunade(PcAiCard *card, PcAiCard *other)
{
    (void)other;
    return Ov002_AiUsesGiantTrunade((void *)card);
}
