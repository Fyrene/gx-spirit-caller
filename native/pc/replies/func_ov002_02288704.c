#include "../../../src/overlay002/Ov002_AiHasLinkToReplyTo.c"

#include "tests.h"

int test_Ov002_AiHasLinkToReplyTo(PcAiCard *card, PcAiCard *other)
{
    (void)card;
    return Ov002_AiHasLinkToReplyTo(0, (void *)other);
}
