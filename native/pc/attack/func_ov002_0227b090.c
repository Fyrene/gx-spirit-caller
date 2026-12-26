#include "stats.h"

void func_ov002_0227b090(int player, int slot, Ov002CardStats *out) {
    if (data_ov002_022cd524 == player)
        func_ov002_0227aee0(player, slot, out);
    else
        func_ov002_0227af30(player, slot, out);
}
