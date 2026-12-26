#include "choice.h"
int func_ov002_0227d850(int a, int b, int c) {
    (void)b;
    int n = 1 - a;
    int r = func_ov002_0228cdc0(n, c, 0);
    if (r >= 0)
        return (unsigned short)((n & 0xff) | ((unsigned char)r << 8));
    r = func_ov002_0228d0ac(a, c, 0);
    if (r < 0)
        return -1;
    return (unsigned short)((a & 0xff) | ((unsigned char)r << 8));
}
