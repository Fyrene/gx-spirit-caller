#include "../../../src/overlay002/Ov002_AiUsesTheDarkDoor.c"

#include "tests.h"

int test_Ov002_AiUsesTheDarkDoor(PcAiCard *card, PcAiCard *other)
{
    (void)other;
    return Ov002_AiUsesTheDarkDoor((void *)card, 0);
}
