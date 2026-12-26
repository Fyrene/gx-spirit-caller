#include "../../../src/overlay002/Ov002_AiUsesLastWill.c"

#include "tests.h"

int test_Ov002_AiUsesLastWill(PcAiCard *card, PcAiCard *other)
{
    (void)other;
    return Ov002_AiUsesLastWill((void *)card);
}
