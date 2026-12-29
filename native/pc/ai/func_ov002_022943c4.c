#include "predicates.h"

/* Ov002_AiHasOwnEquipTarget: helper(self, bit0, -1, 0); bool tail.
 *
 * Variant V7, size 0x2c. Bool-from-helper
 * recipe + arg variant.
 */

struct F022943c4_F2 {
    unsigned short bit0 : 1;
    unsigned short pad  : 5;
    unsigned short tag6 : 6;
    unsigned short rest : 4;
};

struct F022943c4_Self {
    unsigned short f0;
    struct F022943c4_F2 f2;
};

extern int Ov002_AiPickEquipTarget(struct F022943c4_Self *self, unsigned int bit0, int mask, unsigned int zero);

int Ov002_AiHasOwnEquipTarget(void *source, int unused1) {
    struct F022943c4_Self *self = source;
    (void)unused1;
    return Ov002_AiPickEquipTarget(self, self->f2.bit0, ~0, 0) >= 0;
}

#include "tests.h"

int test_Ov002_AiHasOwnEquipTarget(PcAiCard *card, PcAiCard *other)
{
    (void)other;
    return Ov002_AiHasOwnEquipTarget((void *)card, 0);
}
