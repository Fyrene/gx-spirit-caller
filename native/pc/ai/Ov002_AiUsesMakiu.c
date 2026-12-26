#include "../../../src/overlay002/Ov002_AiUsesMakiu.c"

#include "tests.h"

int test_Ov002_AiUsesMakiu(PcAiCard *card, PcAiCard *other)
{
    (void)other;
    return Ov002_AiUsesMakiu((void *)card);
}
