/* Ov002_StartTributeSelf: interleaved 2-bitfield, helper(bit0, fld5); return 1.
 */

struct F021f6378_F2 {
    unsigned short bit0 : 1;
    unsigned short fld5 : 5;
    unsigned short rest : 10;
};
struct F021f6378_Self {
    unsigned short pad0;
    struct F021f6378_F2 f2;
};

extern void Ov002_TributeOwnSlot(unsigned int bit, unsigned int fld);

int Ov002_StartTributeSelf(struct F021f6378_Self *self, int unused1) {
    (void)unused1;
    Ov002_TributeOwnSlot(self->f2.bit0, self->f2.fld5);
    return 1;
}

#include "adapter.h"
GX_CONTEXT_FLAG(Ov002_StartTributeSelf)
