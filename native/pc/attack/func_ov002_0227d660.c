#include "stats.h"
extern unsigned func_ov002_0227d5f8(int player, int arg);
extern int func_ov002_0227d684(int player, int arg, int n);

int func_ov002_0227d660(int player, int arg) {
    unsigned n = func_ov002_0227d5f8(player, arg);
    return func_ov002_0227d684(player, arg, n);
}
