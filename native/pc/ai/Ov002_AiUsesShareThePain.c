#include "../../../src/overlay002/Ov002_AiUsesShareThePain.c"

#include "tests.h"

int test_Ov002_AiUsesShareThePain(PcAiCard *card, PcAiCard *other)
{
    (void)other;
    return Ov002_AiUsesShareThePain((void *)card);
}
