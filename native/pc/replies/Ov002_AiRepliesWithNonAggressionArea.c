#include "../../../src/overlay002/Ov002_AiRepliesWithNonAggressionArea.c"

#include "tests.h"

int test_Ov002_AiRepliesWithNonAggressionArea(PcAiCard *card, PcAiCard *other)
{
    (void)other;
    return Ov002_AiRepliesWithNonAggressionArea((void *)card);
}
