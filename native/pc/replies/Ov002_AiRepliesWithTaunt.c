#include "../../../src/overlay002/Ov002_AiRepliesWithTaunt.c"

#include "tests.h"

int test_Ov002_AiRepliesWithTaunt(PcAiCard *card, PcAiCard *other)
{
    (void)other;
    return Ov002_AiRepliesWithTaunt((void *)card);
}
