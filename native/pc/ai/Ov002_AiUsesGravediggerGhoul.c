#include "../../../src/overlay002/Ov002_AiUsesGravediggerGhoul.c"

#include "tests.h"

int test_Ov002_AiUsesGravediggerGhoul(PcAiCard *card, PcAiCard *other)
{
    (void)other;
    return Ov002_AiUsesGravediggerGhoul((void *)card);
}
