#include "../../../src/overlay002/Ov002_AiRepliesWithGraverobber.c"

#include "tests.h"

int test_Ov002_AiRepliesWithGraverobber(PcAiCard *card, PcAiCard *other)
{
    return Ov002_AiRepliesWithGraverobber((void *)card, (void *)other);
}
