#include "../../../src/overlay002/Ov002_AiRepliesWithBubbleIllusion.c"

#include "tests.h"

int test_Ov002_AiRepliesWithBubbleIllusion(PcAiCard *card, PcAiCard *other)
{
    (void)other;
    return Ov002_AiRepliesWithBubbleIllusion((void *)card);
}
