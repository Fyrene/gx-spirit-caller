#include "../../../src/overlay002/Ov002_AiHasFittingBorrowedMonster.c"

#include "tests.h"

int test_Ov002_AiHasFittingBorrowedMonster(PcAiCard *card, PcAiCard *other)
{
    (void)other;
    return Ov002_AiHasFittingBorrowedMonster((void *)card);
}
