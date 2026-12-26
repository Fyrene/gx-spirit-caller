#include "../../../src/overlay002/Ov002_AiUsesMassDriver.c"

#include "tests.h"

int test_Ov002_AiUsesMassDriver(PcAiCard *card, PcAiCard *other)
{
    (void)other;
    return Ov002_AiUsesMassDriver((void *)card, 0);
}
