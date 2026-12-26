#include "../../../src/overlay002/Ov002_AiUsesMachineDuplication.c"

#include "tests.h"

int test_Ov002_AiUsesMachineDuplication(PcAiCard *card, PcAiCard *other)
{
    (void)other;
    return Ov002_AiUsesMachineDuplication((void *)card);
}
