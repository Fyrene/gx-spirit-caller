#include "../card_list.h"
extern Ov002CardWord gOv002_CardListCards[];

extern int Ov002_AiIsListCardSelected(int idx);

int Ov002_AiFindUnselectedCardByOwnerAndId(u32 bit, u32 lo) {
    int i;
    for (i = 0; i < gOv002_CardList.count; i++) {
        if (Ov002_AiIsListCardSelected(i) == 0 && lo == gOv002_CardListCards[i].id &&
            bit == gOv002_CardListCards[i].player) {
            return i;
        }
    }
    return -1;
}
