#include "../../../src/overlay002/Ov002_AiRepliesWithOptionHunter.c"

#include "tests.h"

int test_Ov002_AiRepliesWithOptionHunter(PcAiCard *card, PcAiCard *other)
{
    (void)other;
    return Ov002_AiRepliesWithOptionHunter((void *)card);
}
