#include "../../../src/overlay002/Ov002_AiRepliesWithSolomonsLawbook.c"

#include "tests.h"

int test_Ov002_AiRepliesWithSolomonsLawbook(PcAiCard *card, PcAiCard *other)
{
    (void)other;
    return Ov002_AiRepliesWithSolomonsLawbook((void *)card);
}
