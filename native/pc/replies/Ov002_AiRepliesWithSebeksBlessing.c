#include "../../../src/overlay002/Ov002_AiRepliesWithSebeksBlessing.c"

#include "tests.h"

int test_Ov002_AiRepliesWithSebeksBlessing(PcAiCard *card, PcAiCard *other)
{
    (void)other;
    return Ov002_AiRepliesWithSebeksBlessing((void *)card);
}
