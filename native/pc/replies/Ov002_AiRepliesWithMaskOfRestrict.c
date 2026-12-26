#include "../../../src/overlay002/Ov002_AiRepliesWithMaskOfRestrict.c"

#include "tests.h"

int test_Ov002_AiRepliesWithMaskOfRestrict(PcAiCard *card, PcAiCard *other)
{
    (void)other;
    return Ov002_AiRepliesWithMaskOfRestrict((void *)card);
}
