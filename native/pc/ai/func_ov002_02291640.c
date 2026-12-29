#include "../../../src/overlay002/Ov002_AiShouldClearBackRows.c"

#include "tests.h"

int test_Ov002_AiShouldClearBackRows(PcAiCard *card, PcAiCard *other)
{
    (void)other;
    return Ov002_AiShouldClearBackRows((void *)card);
}
