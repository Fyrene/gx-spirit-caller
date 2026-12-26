#include "../card_list.h"
extern Ov002CardWord data_ov002_022cdc88[];

extern int func_ov002_0227e76c(int idx);

int func_ov002_0227edc4(u32 bit, u32 lo) {
    int i;
    for (i = 0; i < data_ov002_022cdc78.count; i++) {
        if (func_ov002_0227e76c(i) == 0 && lo == data_ov002_022cdc88[i].id &&
            bit == data_ov002_022cdc88[i].player) {
            return i;
        }
    }
    return -1;
}
