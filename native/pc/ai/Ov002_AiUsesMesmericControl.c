#include "../../../src/overlay002/Ov002_AiUsesMesmericControl.c"

#include "tests.h"

int test_Ov002_AiUsesMesmericControl(PcAiCard *card, PcAiCard *other)
{
    (void)other;
    return Ov002_AiUsesMesmericControl((void *)card);
}
