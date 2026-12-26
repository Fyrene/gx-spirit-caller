#include "../../../src/overlay002/Ov002_AiUsesTheShallowGrave.c"

#include "tests.h"

int test_Ov002_AiUsesTheShallowGrave(PcAiCard *card, PcAiCard *other)
{
    (void)other;
    return Ov002_AiUsesTheShallowGrave((void *)card);
}
