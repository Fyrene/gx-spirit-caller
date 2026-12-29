#include "../../../src/overlay002/Ov002_AiUsesCard5384.c"

#include "tests.h"

int test_Ov002_AiUsesCard5384(PcAiCard *card, PcAiCard *other)
{
    (void)other;
    return Ov002_AiUsesCard5384((void *)card);
}
