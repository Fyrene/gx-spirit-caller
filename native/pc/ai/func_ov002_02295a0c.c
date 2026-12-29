#include "../../../src/overlay002/Ov002_AiUsesCard4919.c"

#include "tests.h"

int test_Ov002_AiUsesCard4919(PcAiCard *card, PcAiCard *other)
{
    (void)other;
    return Ov002_AiUsesCard4919((void *)card);
}
