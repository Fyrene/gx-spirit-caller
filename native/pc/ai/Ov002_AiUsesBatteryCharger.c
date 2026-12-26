#include "../../../src/overlay002/Ov002_AiUsesBatteryCharger.c"

#include "tests.h"

int test_Ov002_AiUsesBatteryCharger(PcAiCard *card, PcAiCard *other)
{
    (void)other;
    return Ov002_AiUsesBatteryCharger((void *)card);
}
