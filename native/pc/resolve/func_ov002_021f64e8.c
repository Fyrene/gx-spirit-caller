/* Ov002_StartOptionalBattleLossPayment: tag6 bitfield + helper-tail.
 *
 *     ldrh tag6; cmp r2, #0x16; movne r0, #1; popne
 *     bl Ov002_StartOptionalLifePointCost; pop
 */
struct FuncOv002021f64e8Self {
    unsigned short f0;
    struct {
        unsigned short pad  : 6;
        unsigned short tag6 : 6;
        unsigned short top  : 4;
    } f2;
};

extern int Ov002_StartOptionalLifePointCost(struct FuncOv002021f64e8Self *self, void *arg);

int Ov002_StartOptionalBattleLossPayment(struct FuncOv002021f64e8Self *self, void *arg) {
    if (self->f2.tag6 != 0x16) return 1;
    return Ov002_StartOptionalLifePointCost(self, arg);
}

#include "adapter.h"
GX_RECORDS(Ov002_StartOptionalBattleLossPayment, 0)
