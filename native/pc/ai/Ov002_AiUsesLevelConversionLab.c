#include "../../../src/overlay002/Ov002_AiUsesLevelConversionLab.c"

#include "tests.h"

int test_Ov002_AiUsesLevelConversionLab(PcAiCard *card, PcAiCard *other)
{
    (void)other;
    return Ov002_AiUsesLevelConversionLab((void *)card);
}
