#include "../../../src/overlay002/Ov002_AiUsesBigWaveSmallWave.c"

#include "tests.h"

int test_Ov002_AiUsesBigWaveSmallWave(PcAiCard *card, PcAiCard *other)
{
    (void)other;
    return Ov002_AiUsesBigWaveSmallWave((void *)card);
}
