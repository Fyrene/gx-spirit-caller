#include "../../../src/overlay002/Ov002_AiRepliesWithEternalDread.c"

#include "tests.h"

int test_Ov002_AiRepliesWithEternalDread(PcAiCard *card, PcAiCard *other)
{
    (void)other;
    return Ov002_AiRepliesWithEternalDread((void *)card);
}
