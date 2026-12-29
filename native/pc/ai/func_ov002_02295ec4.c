#include "../../../src/overlay002/Ov002_AiUsesCard6250.c"

#include "tests.h"

int test_Ov002_AiUsesCard6250(PcAiCard *card, PcAiCard *other)
{
    (void)other;
    return Ov002_AiUsesCard6250((void *)card, 0);
}
