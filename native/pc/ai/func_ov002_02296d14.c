#include "../../../src/overlay002/Ov002_AiUsesCard6392.c"

#include "tests.h"

int test_Ov002_AiUsesCard6392(PcAiCard *card, PcAiCard *other)
{
    (void)other;
    return Ov002_AiUsesCard6392((void *)card);
}
