#include "../../../src/overlay002/Ov002_AiUsesDarkMagicCurtain.c"

#include "tests.h"

int test_Ov002_AiUsesDarkMagicCurtain(PcAiCard *card, PcAiCard *other)
{
    (void)other;
    return Ov002_AiUsesDarkMagicCurtain((void *)card);
}
