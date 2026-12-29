#include "../../../src/overlay002/Ov002_AiHasFittingOwnSlot.c"

#include "tests.h"

int test_Ov002_AiHasFittingOwnSlot(PcAiCard *card, PcAiCard *other)
{
    (void)other;
    return Ov002_AiHasFittingOwnSlot((void *)card);
}
