#include "../../../src/overlay002/Ov002_AiUsesChthonianAlliance.c"

#include "tests.h"

int test_Ov002_AiUsesChthonianAlliance(PcAiCard *card, PcAiCard *other)
{
    (void)other;
    return Ov002_AiUsesChthonianAlliance((void *)card);
}
