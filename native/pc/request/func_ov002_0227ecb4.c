#include "../card_list.h"
extern Ov002CardWord gOv002_CardListCards[];
extern int Ov002_AiIsListCardSelected(int unused0);
extern unsigned int Ov002_Random(unsigned int x);
int Ov002_AiPickRandomListCardExceptId(u32 target) {
    int i;
    u32 count = 0;
    for (i = 0; i < gOv002_CardList.count; i++) {
        if (Ov002_AiIsListCardSelected(i) == 0) {
            if (target != gOv002_CardListCards[i].id)
                count++;
        }
    }
    if (count == 0) {
        for (i = 0; i < gOv002_CardList.count; i++) {
            if (Ov002_AiIsListCardSelected(i) == 0)
                return i;
        }
    } else {
        u32 pick = Ov002_Random(count);
        for (i = 0; i < gOv002_CardList.count; i++) {
            if (Ov002_AiIsListCardSelected(i) == 0) {
                if (target != gOv002_CardListCards[i].id) {
                    if (pick-- == 0)
                        return i;
                }
            }
        }
    }
    return -1;
}
