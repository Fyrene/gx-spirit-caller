#include "../card_list.h"
extern Ov002CardWord data_ov002_022cdc88[];
extern int func_ov002_0227e76c(int unused0);
extern unsigned int Ov002_Random(unsigned int x);
int func_ov002_0227ecb4(u32 target) {
    int i;
    u32 count = 0;
    for (i = 0; i < data_ov002_022cdc78.count; i++) {
        if (func_ov002_0227e76c(i) == 0) {
            if (target != data_ov002_022cdc88[i].id)
                count++;
        }
    }
    if (count == 0) {
        for (i = 0; i < data_ov002_022cdc78.count; i++) {
            if (func_ov002_0227e76c(i) == 0)
                return i;
        }
    } else {
        u32 pick = Ov002_Random(count);
        for (i = 0; i < data_ov002_022cdc78.count; i++) {
            if (func_ov002_0227e76c(i) == 0) {
                if (target != data_ov002_022cdc88[i].id) {
                    if (pick-- == 0)
                        return i;
                }
            }
        }
    }
    return -1;
}
