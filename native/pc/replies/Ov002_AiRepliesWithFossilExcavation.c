#include "../../../src/overlay002/Ov002_AiRepliesWithFossilExcavation.c"

#include "tests.h"

int test_Ov002_AiRepliesWithFossilExcavation(PcAiCard *card, PcAiCard *other)
{
    (void)other;
    return Ov002_AiRepliesWithFossilExcavation((void *)card, 0);
}
