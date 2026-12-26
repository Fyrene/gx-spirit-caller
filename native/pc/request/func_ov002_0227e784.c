#include "../card_list.h"
extern Ov002CardWord data_ov002_022cdc88[];

extern int func_ov002_0227e76c(int index);

int func_ov002_0227e784(int target) {
    int index;
    for (index = 0; index < data_ov002_022cdc78.count; index++) {
        if (func_ov002_0227e76c(index) == 0) {
            if (target == (int)data_ov002_022cdc88[index].id)
                return index;
        }
    }
    return -1;
}
