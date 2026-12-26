#include "../../../src/overlay002/Ov002_AiRepliesWithChthonianBlast.c"

#include "tests.h"

int test_Ov002_AiRepliesWithChthonianBlast(PcAiCard *card, PcAiCard *other)
{
    (void)other;
    return Ov002_AiRepliesWithChthonianBlast((void *)card);
}
