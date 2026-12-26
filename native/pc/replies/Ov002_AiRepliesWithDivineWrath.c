#include "../../../src/overlay002/Ov002_AiRepliesWithDivineWrath.c"

#include "tests.h"

int test_Ov002_AiRepliesWithDivineWrath(PcAiCard *card, PcAiCard *other)
{
    return Ov002_AiRepliesWithDivineWrath((void *)card, (void *)other);
}
