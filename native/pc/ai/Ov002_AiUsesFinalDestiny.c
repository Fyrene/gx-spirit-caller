#include "../../../src/overlay002/Ov002_AiUsesFinalDestiny.c"

#include "tests.h"

int test_Ov002_AiUsesFinalDestiny(PcAiCard *card, PcAiCard *other)
{
    (void)other;
    return Ov002_AiUsesFinalDestiny((void *)card);
}
