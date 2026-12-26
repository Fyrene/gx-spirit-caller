#include "../../../src/overlay002/Ov002_AiRepliesWithAHeroEmerges.c"

#include "tests.h"

int test_Ov002_AiRepliesWithAHeroEmerges(PcAiCard *card, PcAiCard *other)
{
    (void)other;
    return Ov002_AiRepliesWithAHeroEmerges((void *)card);
}
