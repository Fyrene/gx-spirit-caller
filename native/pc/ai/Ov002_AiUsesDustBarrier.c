#include "../../../src/overlay002/Ov002_AiUsesDustBarrier.c"

#include "tests.h"

int test_Ov002_AiUsesDustBarrier(PcAiCard *card, PcAiCard *other)
{
    (void)other;
    return Ov002_AiUsesDustBarrier((void *)card, 0);
}
