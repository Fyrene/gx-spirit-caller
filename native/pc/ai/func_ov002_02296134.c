#include "../../../src/overlay002/Ov002_AiUsesCard5951.c"

#include "tests.h"

int test_Ov002_AiUsesCard5951(PcAiCard *card, PcAiCard *other)
{
    (void)other;
    return Ov002_AiUsesCard5951((void *)card);
}
