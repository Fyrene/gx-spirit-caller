#include "../../../src/overlay002/Ov002_AiRepliesWithXingZhenHu.c"

#include "tests.h"

int test_Ov002_AiRepliesWithXingZhenHu(PcAiCard *card, PcAiCard *other)
{
    (void)other;
    return Ov002_AiRepliesWithXingZhenHu((void *)card);
}
