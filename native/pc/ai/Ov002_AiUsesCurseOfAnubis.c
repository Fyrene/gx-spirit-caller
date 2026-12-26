#include "../../../src/overlay002/Ov002_AiUsesCurseOfAnubis.c"

#include "tests.h"

int test_Ov002_AiUsesCurseOfAnubis(PcAiCard *card, PcAiCard *other)
{
    (void)other;
    return Ov002_AiUsesCurseOfAnubis((void *)card);
}
