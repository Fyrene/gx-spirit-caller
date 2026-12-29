#include "../../../src/overlay002/Ov002_AiShouldActivateFieldEffect.c"

#include "tests.h"

int test_Ov002_AiShouldActivateFieldEffect(PcAiCard *card, PcAiCard *other)
{
    (void)other;
    return Ov002_AiShouldActivateFieldEffect((void *)card, 0);
}
