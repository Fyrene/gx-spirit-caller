#include "choice.h"
int Ov002_AiPickFallbackTributeFromMask(int a, int b, int c) {
    (void)b;
    int n = 1 - a;
    int r = Ov002_AiPickPriorityOrStrongSlot(n, c, 0);
    if (r >= 0)
        return (unsigned short)((n & 0xff) | ((unsigned char)r << 8));
    r = Ov002_AiPickExpendableSlot(a, c, 0);
    if (r < 0)
        return -1;
    return (unsigned short)((a & 0xff) | ((unsigned char)r << 8));
}
