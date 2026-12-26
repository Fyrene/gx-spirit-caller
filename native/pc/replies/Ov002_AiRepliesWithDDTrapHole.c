#include "../../../src/overlay002/Ov002_AiRepliesWithDDTrapHole.c"

#include "tests.h"

int test_Ov002_AiRepliesWithDDTrapHole(PcAiCard *card, PcAiCard *other)
{
    (void)other;
    return Ov002_AiRepliesWithDDTrapHole((void *)card);
}
