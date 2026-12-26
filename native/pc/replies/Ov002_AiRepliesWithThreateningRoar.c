#include "../../../src/overlay002/Ov002_AiRepliesWithThreateningRoar.c"

#include "tests.h"

int test_Ov002_AiRepliesWithThreateningRoar(PcAiCard *card, PcAiCard *other)
{
    (void)other;
    return Ov002_AiRepliesWithThreateningRoar((void *)card);
}
