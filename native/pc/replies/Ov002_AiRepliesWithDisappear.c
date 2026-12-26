#include "../../../src/overlay002/Ov002_AiRepliesWithDisappear.c"

#include "tests.h"

int test_Ov002_AiRepliesWithDisappear(PcAiCard *card, PcAiCard *other)
{
    return Ov002_AiRepliesWithDisappear((void *)card, (void *)other);
}
