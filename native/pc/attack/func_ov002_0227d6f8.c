#include "choice.h"
extern unsigned int Ov002_AiGetTributeMask(int arg0, int arg1);
extern int Ov002_AiPickPreferredTributeFromMask(int a, int b, int c);
extern int Ov002_AiPickFallbackTributeFromMask(int a, int b, int c);

extern int Card_GetAttack(int unused0);

int Ov002_AiPickNextTribute(int a, int card, int mode, int count, unsigned short *list) {
    Ov002CardStats stats;
    int flag = mode == 0;
    unsigned int mask = Ov002_AiGetTributeMask(a, flag);
    int i;
    int result;
    for (i = 0; i < count; i++) {
        int packed = list[i];
        mask &= ~(1 << ((unsigned char)(packed >> 8) + (unsigned char)packed * 16));
    }
    result = Ov002_AiPickPreferredTributeFromMask(a, flag, mask);
    if (result != -1)
        return result;
    result = Ov002_AiPickFallbackTributeFromMask(a, flag, mask);
    if (result != -1) {
        Ov002_ComputeCardStats((unsigned char)result, (unsigned char)((unsigned short)result >> 8),
                               &stats);
        if (card == 0x1388 || card == 0x1654 || card == 0x1688) {
            if (stats.baseAttack > 0)
                return result;
        }
        if (stats.unk10 < 6) {
            if (Card_GetAttack(card) > stats.attack)
                return result;
        }
    }
    return -1;
}
