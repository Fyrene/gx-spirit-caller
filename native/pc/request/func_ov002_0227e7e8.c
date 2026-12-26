#include "../card_list.h"
extern Ov002CardWord data_ov002_022cdc88[];
/* func_ov002_0227e7e8: scan data_ov002_022cdc88 slots (count at
 * data_ov002_022cdc78+0xc, same precheck/for-loop idiom as
 * func_ov002_0227e784), skipping any index for which func_ov002_0227e76c
 * returns nonzero. For the first surviving slot whose id fails the
 * func_ov002_02281994 self-query, return its index if either
 * func_ov002_022815a4(id,0) is nonzero or Card_GetDeckLimit(id) < 3. Returns -1
 * if no index qualifies. */

extern int func_ov002_0227e76c(int index);
extern int func_ov002_02281994(int player, int id);
extern int func_ov002_022815a4(int id, int b);
extern int Card_GetDeckLimit(int id);

int func_ov002_0227e7e8(int player) {
    int index;
    for (index = 0; index < data_ov002_022cdc78.count; index++) {
        int id;
        if (func_ov002_0227e76c(index) != 0)
            continue;
        id = data_ov002_022cdc88[index].id;
        if (func_ov002_02281994(player, id) != 0)
            continue;
        if (func_ov002_022815a4(id, 0) != 0)
            return index;
        if (Card_GetDeckLimit(id) < 3)
            return index;
    }
    return -1;
}
