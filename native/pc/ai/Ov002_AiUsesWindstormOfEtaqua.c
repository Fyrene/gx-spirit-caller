#include "../../../src/overlay002/Ov002_AiUsesWindstormOfEtaqua.c"

#include "tests.h"

int test_Ov002_AiUsesWindstormOfEtaqua(PcAiCard *card, PcAiCard *other)
{
    (void)other;
    return Ov002_AiUsesWindstormOfEtaqua((void *)card);
}
