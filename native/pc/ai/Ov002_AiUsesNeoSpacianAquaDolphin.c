#include "../../../src/overlay002/Ov002_AiUsesNeoSpacianAquaDolphin.c"

#include "tests.h"

int test_Ov002_AiUsesNeoSpacianAquaDolphin(PcAiCard *card, PcAiCard *other)
{
    (void)other;
    return Ov002_AiUsesNeoSpacianAquaDolphin((void *)card, 0);
}
