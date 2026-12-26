#include "../../../src/overlay002/Ov002_AiUsesWaveMotionCannon.c"

#include "tests.h"

int test_Ov002_AiUsesWaveMotionCannon(PcAiCard *card, PcAiCard *other)
{
    (void)other;
    return Ov002_AiUsesWaveMotionCannon((void *)card);
}
