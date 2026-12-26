#include "card_list.h"
extern unsigned short data_ov002_022ce088[256];

void func_ov002_021afffc(int id) {
    for (int i = 0; i < data_ov002_022cdc78.count; ++i) {
        if (id == data_ov002_022ce088[i] >> 8) {
            data_ov002_022cdc78.index = i;
            return;
        }
    }
    data_ov002_022cdc78.index = -1;
}
