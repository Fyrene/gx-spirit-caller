#include "game/ov002_duel.h"

extern int Ov002_GetSlotEffectValueByKind(int arg0, int arg1, int arg2, int arg3);
extern int Ov002_CountActiveCardsOf(int arg0, int arg1, int arg2);
extern int Ov002_CountSlotEffectsByKind(int arg0, int arg1, int arg2, int arg3);
extern int Ov002_TryTriggerEffect(int arg0, int arg1, int arg2);
extern void Ov002_QueueRemoveSlotEffectByKind(int arg0, int arg1, int arg2, int arg3, int arg4);

int Ov002_EndPhaseSuperRejuvenation(int player) {
    int i = gOv002_Duel.scanIndex;

    if ((unsigned)i >= 2) {
        goto ret_one;
    }
    do {
        int xorVal = player ^ i;
        int r7 = Ov002_GetSlotEffectValueByKind(xorVal, 11, 0x14e2, 1);
        if (r7 > 0) {
            if (Ov002_CountActiveCardsOf(1 - xorVal, 0x178b, -1) == 0) {
                int a = Ov002_CountSlotEffectsByKind(xorVal, 11, 0x14e2, 1);
                int b = Ov002_CountSlotEffectsByKind(xorVal, 11, 0x14e2, 2);
                int prod = a * b;
                if (prod != 0) {
                    int packed = ((u32)xorVal << 31) & (int)0x80000000;
                    packed |= 0x0a5014e2;
                    Ov002_TryTriggerEffect(packed, (u16)r7, prod);
                    Ov002_QueueRemoveSlotEffectByKind(xorVal, 11, 0x14e2, 2, 1);
                    return 0;
                }
            }
        }
        i = gOv002_Duel.scanIndex + 1;
        gOv002_Duel.scanIndex = i;
    } while ((unsigned)i < 2);
ret_one:
    return 1;
}
