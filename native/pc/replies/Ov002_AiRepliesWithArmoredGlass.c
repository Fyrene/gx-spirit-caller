#include "../../../src/overlay002/Ov002_AiRepliesWithArmoredGlass.c"

#include "tests.h"

int test_Ov002_AiRepliesWithArmoredGlass(PcAiCard *card, PcAiCard *other)
{
    (void)other;
    return Ov002_AiRepliesWithArmoredGlass((void *)card);
}
