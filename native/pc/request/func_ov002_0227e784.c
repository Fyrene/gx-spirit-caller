#include "../card_list.h"
extern Ov002CardWord gOv002_CardListCards[];

extern int Ov002_AiIsListCardSelected(int index);

int Ov002_AiFindUnselectedCardById(int target) {
    int index;
    for (index = 0; index < gOv002_CardList.count; index++) {
        if (Ov002_AiIsListCardSelected(index) == 0) {
            if (target == (int)gOv002_CardListCards[index].id)
                return index;
        }
    }
    return -1;
}
