#include "../../../src/overlay002/Ov002_AiUsesExcavationOfMageStones.c"

#include "tests.h"

int test_Ov002_AiUsesExcavationOfMageStones(PcAiCard *card, PcAiCard *other)
{
    (void)other;
    return Ov002_AiUsesExcavationOfMageStones((void *)card);
}
