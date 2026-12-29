#include "predicates.h"

/* Ov002_AiHasListableCards: int n = helper1(self); helper2(bit0, f0, n) <CMP> N.
 *
 * Variant Shape_alpha, size 0x34. Bool-from-helper
 * recipe + arg variant.
 */

struct F02291214_F2 {
    unsigned short bit0 : 1;
    unsigned short pad  : 5;
    unsigned short tag6 : 6;
    unsigned short rest : 4;
};

struct F02291214_Self {
    unsigned short f0;
    struct F02291214_F2 f2;
};

extern int Ov002_GetCardListArgument(struct F02291214_Self *self);
extern int Ov002_CountListableCards(unsigned int bit0, unsigned int f0, int n);

int Ov002_AiHasListableCards(void *source, int unused1) {
    struct F02291214_Self *self = source;
    (void)unused1;
    int n = Ov002_GetCardListArgument(self);
    return Ov002_CountListableCards(self->f2.bit0, self->f0, n) > 0;
}

#include "tests.h"

int test_Ov002_AiHasListableCards(PcAiCard *card, PcAiCard *other)
{
    (void)other;
    return Ov002_AiHasListableCards((void *)card, 0);
}
