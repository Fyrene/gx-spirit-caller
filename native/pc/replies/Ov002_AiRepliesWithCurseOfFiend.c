#include "../../../src/overlay002/Ov002_AiRepliesWithCurseOfFiend.c"

#include "tests.h"

int test_Ov002_AiRepliesWithCurseOfFiend(PcAiCard *card, PcAiCard *other)
{
    (void)other;
    return Ov002_AiRepliesWithCurseOfFiend((void *)card);
}
