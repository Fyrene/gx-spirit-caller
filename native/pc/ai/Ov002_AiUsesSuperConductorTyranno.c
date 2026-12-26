#include "../../../src/overlay002/Ov002_AiUsesSuperConductorTyranno.c"

#include "tests.h"

int test_Ov002_AiUsesSuperConductorTyranno(PcAiCard *card, PcAiCard *other)
{
    (void)other;
    return Ov002_AiUsesSuperConductorTyranno((void *)card);
}
