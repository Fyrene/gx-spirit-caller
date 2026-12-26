#include "../../../src/overlay002/Ov002_AiUsesFallingDown.c"

#include "tests.h"

int test_Ov002_AiUsesFallingDown(PcAiCard *card, PcAiCard *other)
{
    (void)other;
    return Ov002_AiUsesFallingDown((void *)card, 0);
}
