#include "../../../src/overlay002/Ov002_AiUsesMindControl.c"

#include "tests.h"

int test_Ov002_AiUsesMindControl(PcAiCard *card, PcAiCard *other)
{
    (void)other;
    return Ov002_AiUsesMindControl((void *)card);
}
