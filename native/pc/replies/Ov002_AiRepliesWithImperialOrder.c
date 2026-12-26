#include "../../../src/overlay002/Ov002_AiRepliesWithImperialOrder.c"

#include "tests.h"

int test_Ov002_AiRepliesWithImperialOrder(PcAiCard *card, PcAiCard *other)
{
    return Ov002_AiRepliesWithImperialOrder((void *)card, (void *)other);
}
