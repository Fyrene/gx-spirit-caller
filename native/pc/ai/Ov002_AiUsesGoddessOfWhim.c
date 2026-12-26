#include "../../../src/overlay002/Ov002_AiUsesGoddessOfWhim.c"

#include "tests.h"

int test_Ov002_AiUsesGoddessOfWhim(PcAiCard *card, PcAiCard *other)
{
    (void)other;
    return Ov002_AiUsesGoddessOfWhim((void *)card);
}
