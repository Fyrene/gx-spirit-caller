#include "../../../src/overlay002/Ov002_AiUsesTremendousFire.c"

#include "tests.h"

int test_Ov002_AiUsesTremendousFire(PcAiCard *card, PcAiCard *other)
{
    (void)other;
    return Ov002_AiUsesTremendousFire((void *)card);
}
