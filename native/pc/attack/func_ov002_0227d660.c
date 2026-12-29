#include "stats.h"
extern unsigned Ov002_AiGetTributeMask(int player, int arg);
extern int Ov002_AiPickPreferredTributeFromMask(int player, int arg, int n);

int Ov002_AiFindPreferredTribute(int player, int arg) {
    unsigned n = Ov002_AiGetTributeMask(player, arg);
    return Ov002_AiPickPreferredTributeFromMask(player, arg, n);
}
