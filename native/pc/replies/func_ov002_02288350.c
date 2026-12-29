#include "../../../src/overlay002/Ov002_AiDealsThousandOrLethal.c"

#include "tests.h"

int test_Ov002_AiDealsThousandOrLethal(PcAiCard *card, PcAiCard *other)
{
    (void)other;
    return Ov002_AiDealsThousandOrLethal((void *)card);
}
