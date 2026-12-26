#include "../card_list.h"
#include <stdlib.h>
extern Ov002CardWord data_ov002_022cdc88[256];
extern unsigned short data_ov002_022ce088[256];

Ov002CardWord *func_ov002_021b004c(int id) {
    int count = data_ov002_022cdc78.count;
    if (count < 0 || count > 255)
        abort();
    int i = 0;
    while (i < count && (data_ov002_022ce088[i] >> 8) != id)
        ++i;
    return &data_ov002_022cdc88[i];
}
