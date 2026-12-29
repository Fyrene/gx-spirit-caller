#include "stats.h"
/* Ov002_AiPickPreferredTributeFromMask (ov002, class D) — two-path byte-pack. Confirmed sig from
 * sibling 0227d6f8.c: Ov002_AiPickPreferredTributeFromMask(int a, int b, int c) -> int (b unused).
 * Tries 0228cdc0(1-a, c, 0); on success packs (u16)((1-a)&0xff | (res&0xff)<<8).
 * Else tries 0228d0ac(a, c, 1); on <0 return -1; else pack (a&0xff|(res&0xff)<<8). */
typedef unsigned char u8;
typedef unsigned short u16;

int Ov002_AiPickPreferredTributeFromMask(int a, int b, int c) {
    (void)b;
    int r;
    int alt = 1 - a;
    r = Ov002_AiPickPriorityOrStrongSlot(alt, c, 0);
    if (r >= 0)
        return (u16)((u8)alt | ((u8)r << 8));
    r = Ov002_AiPickExpendableSlot(a, c, 1);
    if (r < 0)
        return -1;
    return (u16)((u8)a | ((u8)r << 8));
}
