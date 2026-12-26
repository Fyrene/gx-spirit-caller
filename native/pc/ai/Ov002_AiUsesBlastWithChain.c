#include "../../../src/overlay002/Ov002_AiUsesBlastWithChain.c"

#include "tests.h"

int test_Ov002_AiUsesBlastWithChain(PcAiCard *card, PcAiCard *other)
{
    (void)other;
    return Ov002_AiUsesBlastWithChain((void *)card);
}
