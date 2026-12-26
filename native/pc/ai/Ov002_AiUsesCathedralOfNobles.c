#include "../../../src/overlay002/Ov002_AiUsesCathedralOfNobles.c"

#include "tests.h"

int test_Ov002_AiUsesCathedralOfNobles(PcAiCard *card, PcAiCard *other)
{
    (void)other;
    return Ov002_AiUsesCathedralOfNobles((void *)card, 0);
}
