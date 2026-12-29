/* Ov002_ResolveDestroyOnThreeMatchingCoins: dispatch on CE288->f_5a8 (gOv002_Chain+0x5a8).
 * v==0x80: submit a kind-21 request via Ov002_RequestCoinToss(b0,row,3,1) and
 * return 0x7f. v==0x7f: check gOv002_DuelRequestAndReply+0xb2 (u16); if ==3 call
 * Ov002_GetFittingSlots(self) and forward the result to
 * Ov002_DestroySlots(self, result); else if ==0, do the same via
 * Ov002_GetSlotMaskWhere(self, &Ov002_FitsSlotOwnAffectedMonster). Otherwise (neither v
 * value) return 0. */
struct Self0222d2f8 {
    unsigned short f_0;
    unsigned short b0 : 1;
    unsigned short row : 5;
    unsigned short _pad : 10;
};

extern char gOv002_Chain[];
extern char gOv002_DuelRequestAndReply[];
extern void Ov002_RequestCoinToss(int b0, int row, int a2, int a3);
extern int Ov002_GetFittingSlots(void *self);
#include "fits/fits.h"
extern unsigned Ov002_GetSlotMaskWhere(void *, PcFit *);
extern int Ov002_DestroySlots(void *a, int b);

int Ov002_ResolveDestroyOnThreeMatchingCoins(struct Self0222d2f8 *self) {
    int v = *(int *)(gOv002_Chain + 0x5a8);
    int cbret;

    switch (v) {
    case 0x7f:
        goto handle_7f;
    case 0x80:
        break;
    default:
        goto ret0_alt;
    }
    {
        int b0 = self->b0;
        int row = self->row;
        Ov002_RequestCoinToss(b0, row, 3, 1);
    }
    return 0x7f;

handle_7f:
    if (*(unsigned short *)(gOv002_DuelRequestAndReply + 0xb2) == 3) {
        cbret = Ov002_GetFittingSlots(self);
        Ov002_DestroySlots(self, cbret);
        goto ret0_shared;
    }
    if (*(unsigned short *)(gOv002_DuelRequestAndReply + 0xb2) == 0) {
        cbret = Ov002_GetSlotMaskWhere(self, fit_func_ov002_021efac8);
        Ov002_DestroySlots(self, cbret);
    }
ret0_shared:
    return 0;
ret0_alt:
    return 0;
}

#include "adapter.h"

GX_TRIGGER(Ov002_ResolveDestroyOnThreeMatchingCoins)
