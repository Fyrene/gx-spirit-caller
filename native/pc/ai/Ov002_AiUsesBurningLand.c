#include "../../../src/overlay002/Ov002_AiUsesBurningLand.c"

#include "tests.h"

int test_Ov002_AiUsesBurningLand(PcAiCard *card, PcAiCard *other)
{
    (void)other;
    return Ov002_AiUsesBurningLand((void *)card);
}
