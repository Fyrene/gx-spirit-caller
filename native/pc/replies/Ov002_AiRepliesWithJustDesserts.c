#include "../../../src/overlay002/Ov002_AiRepliesWithJustDesserts.c"

#include "tests.h"

int test_Ov002_AiRepliesWithJustDesserts(PcAiCard *card, PcAiCard *other)
{
    (void)other;
    return Ov002_AiRepliesWithJustDesserts((void *)card);
}
