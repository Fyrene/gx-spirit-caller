#include "../../../src/overlay002/Ov002_AiUsesTimidity.c"

#include "tests.h"

int test_Ov002_AiUsesTimidity(PcAiCard *card, PcAiCard *other)
{
    (void)other;
    return Ov002_AiUsesTimidity((void *)card);
}
