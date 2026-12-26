#include "../../../src/overlay002/Ov002_AiUsesGraverobber.c"

#include "tests.h"

int test_Ov002_AiUsesGraverobber(PcAiCard *card, PcAiCard *other)
{
    (void)other;
    return Ov002_AiUsesGraverobber((void *)card);
}
