#include "../../../src/overlay002/Ov002_AiRepliesWithFiendComedian.c"

#include "tests.h"

int test_Ov002_AiRepliesWithFiendComedian(PcAiCard *card, PcAiCard *other)
{
    (void)other;
    return Ov002_AiRepliesWithFiendComedian((void *)card);
}
