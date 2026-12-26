#include "../../../src/overlay002/Ov002_AiUsesJowgenTheSpiritualist.c"

#include "tests.h"

int test_Ov002_AiUsesJowgenTheSpiritualist(PcAiCard *card, PcAiCard *other)
{
    (void)other;
    return Ov002_AiUsesJowgenTheSpiritualist((void *)card);
}
