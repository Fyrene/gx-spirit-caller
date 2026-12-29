#include "../../../src/overlay002/Ov002_AiUsesCard6414.c"

#include "tests.h"

int test_Ov002_AiUsesCard6414(PcAiCard *card, PcAiCard *other)
{
    (void)other;
    return Ov002_AiUsesCard6414((void *)card, 0);
}
