#include "../../../src/overlay002/Ov002_AiUsesTributeDoll.c"

#include "tests.h"

int test_Ov002_AiUsesTributeDoll(PcAiCard *card, PcAiCard *other)
{
    (void)other;
    return Ov002_AiUsesTributeDoll((void *)card);
}
