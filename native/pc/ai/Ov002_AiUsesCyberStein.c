#include "../../../src/overlay002/Ov002_AiUsesCyberStein.c"

#include "tests.h"

int test_Ov002_AiUsesCyberStein(PcAiCard *card, PcAiCard *other)
{
    (void)other;
    return Ov002_AiUsesCyberStein((void *)card);
}
