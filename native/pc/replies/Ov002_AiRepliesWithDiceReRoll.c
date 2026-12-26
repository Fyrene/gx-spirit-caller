#include "../../../src/overlay002/Ov002_AiRepliesWithDiceReRoll.c"

#include "tests.h"

int test_Ov002_AiRepliesWithDiceReRoll(PcAiCard *card, PcAiCard *other)
{
    return Ov002_AiRepliesWithDiceReRoll((void *)card, (void *)other);
}
