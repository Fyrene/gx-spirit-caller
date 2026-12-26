#include "../../../src/overlay002/Ov002_AiUsesReverseTrap.c"

#include "tests.h"

int test_Ov002_AiUsesReverseTrap(PcAiCard *card, PcAiCard *other)
{
    (void)other;
    return Ov002_AiUsesReverseTrap((void *)card);
}
