#include "predicates.h"

/* func_ov002_02291248: single-arg helper, bool-from-int.
 *
 * Orig (0x24, 9 ARM insns):
 *
 *     push  {r3, lr}
 *     ldrh  r0, [r0, #2]
 *     lsl   r0, r0, #31
 *     lsr   r0, r0, #31              ; bit0 extract
 *     bl    func_ov002_02281a74
 *     cmp   r0, #0
 *     movne r0, #1
 *     moveq r0, #0
 *     pop   {r3, pc}
 *
 * Bitfield recipe + bool-coercion of helper return.
 */

struct F02291248_F2 {
    unsigned short bit0 : 1;
    unsigned short pad  : 5;
    unsigned short tag6 : 6;
    unsigned short rest : 4;
};

struct F02291248_Self {
    unsigned short f0;
    struct F02291248_F2 f2;
};

extern int func_ov002_02281a74(unsigned int bit0);

int func_ov002_02291248(void *source, int unused1) {
    struct F02291248_Self *self = source;
    (void)unused1;
    return func_ov002_02281a74(self->f2.bit0) != 0;
}

#include "tests.h"

int test_func_ov002_02291248(PcAiCard *card, PcAiCard *other)
{
    (void)other;
    return func_ov002_02291248((void *)card, 0);
}
