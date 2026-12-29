#include "../../../src/overlay002/Ov002_AiUsesCard5757.c"

#include "tests.h"

int test_Ov002_AiUsesCard5757(PcAiCard *card, PcAiCard *other)
{
    (void)other;
    return Ov002_AiUsesCard5757((void *)card, 0);
}
