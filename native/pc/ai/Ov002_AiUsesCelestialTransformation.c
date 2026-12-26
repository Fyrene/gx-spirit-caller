#include "../../../src/overlay002/Ov002_AiUsesCelestialTransformation.c"

#include "tests.h"

int test_Ov002_AiUsesCelestialTransformation(PcAiCard *card, PcAiCard *other)
{
    (void)other;
    return Ov002_AiUsesCelestialTransformation((void *)card);
}
