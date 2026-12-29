#include "../../../src/overlay002/Ov002_AiUsesCard5972.c"

#include "tests.h"

int test_Ov002_AiUsesCard5972(PcAiCard *card, PcAiCard *other)
{
    (void)other;
    return Ov002_AiUsesCard5972((void *)card);
}
