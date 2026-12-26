#include "../../../src/overlay002/Ov002_AiUsesMysticBox.c"

#include "tests.h"

int test_Ov002_AiUsesMysticBox(PcAiCard *card, PcAiCard *other)
{
    (void)other;
    return Ov002_AiUsesMysticBox((void *)card);
}
