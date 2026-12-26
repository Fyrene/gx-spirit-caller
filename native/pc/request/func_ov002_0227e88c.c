#include "../card_list.h"
extern Ov002CardWord data_ov002_022cdc88[];

extern int func_ov002_0227e76c(int a);
extern int func_ov002_02281994(int player, int id);
extern int Card_GetDeckLimit(int id);

int func_ov002_0227e88c(int arg) {
    Ov002CardWord *p;
    int i;
    unsigned int id;
    i = 0;
    if (i < data_ov002_022cdc78.count) {
        p = data_ov002_022cdc88;
        do {
            if (func_ov002_0227e76c(i) == 0) {
                id = p->id;
                if (func_ov002_02281994(arg, id) == 0) {
                    if (Card_GetDeckLimit(id) <= 1)
                        return i;
                }
            }
            i++;
            p++;
        } while (i < data_ov002_022cdc78.count);
    }
    return -1;
}
