#include "../../../src/overlay002/Ov002_AiUsesSilentFiend.c"

#include "tests.h"

int test_Ov002_AiUsesSilentFiend(PcAiCard *card, PcAiCard *other)
{
    (void)other;
    return Ov002_AiUsesSilentFiend((void *)card);
}
