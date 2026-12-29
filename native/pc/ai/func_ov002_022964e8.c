#include "../../../src/overlay002/Ov002_AiIsBehindOrHasPriorityTarget.c"

#include "tests.h"

int test_Ov002_AiIsBehindOrHasPriorityTarget(PcAiCard *card, PcAiCard *other)
{
    (void)other;
    return Ov002_AiIsBehindOrHasPriorityTarget((void *)card);
}
