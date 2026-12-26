#include "../../../src/overlay002/Ov002_AiUsesInfernoFireBlast.c"

#include "tests.h"

int test_Ov002_AiUsesInfernoFireBlast(PcAiCard *card, PcAiCard *other)
{
    (void)other;
    return Ov002_AiUsesInfernoFireBlast((void *)card);
}
