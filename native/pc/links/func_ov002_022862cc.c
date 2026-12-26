#include "posture.h"
extern int data_ov002_022cd524;
extern int func_ov002_0227b9b8(int a, int b, int c, int d);
extern int func_ov002_0227b174(int a, int x, int y);

int func_ov002_022862cc(int a, int b, int c, int d, u16 *entries, int arg6) {
    Ov002CardStats buf;
    int r;
    data_ov002_022cd524 = a;
    r = func_ov002_0227b9b8(a, b, c, arg6);
    if (r != -1)
        return r;
    func_ov002_02286110(a, b, d, entries, &buf);
    r = func_ov002_0227b174(a, buf.attack, buf.defense);
    if (r != -1)
        return r;
    return buf.attack <= buf.defense;
}
