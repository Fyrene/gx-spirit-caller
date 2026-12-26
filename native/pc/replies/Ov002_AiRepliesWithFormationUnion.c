#include "../../../src/overlay002/Ov002_AiRepliesWithFormationUnion.c"

#include "tests.h"

int test_Ov002_AiRepliesWithFormationUnion(PcAiCard *card, PcAiCard *other)
{
    return Ov002_AiRepliesWithFormationUnion((void *)card, (void *)other);
}
