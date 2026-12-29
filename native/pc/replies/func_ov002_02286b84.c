#include "../../../src/overlay002/Ov002_AiRepliesWithTimeMachine.c"

#include "tests.h"

int test_Ov002_AiRepliesWithTimeMachine(PcAiCard *card, PcAiCard *other)
{
    (void)other;
    return Ov002_AiRepliesWithTimeMachine((void *)card);
}
