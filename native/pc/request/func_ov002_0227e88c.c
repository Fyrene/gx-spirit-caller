#include "../card_list.h"
extern Ov002CardWord gOv002_CardListCards[];

extern int Ov002_AiIsListCardSelected(int a);
extern int Ov002_AiHasCardInHandOrField(int player, int id);
extern int Card_GetDeckLimit(int id);

int Ov002_AiFindMissingCardWithLimitBelowTwo(int arg) {
    Ov002CardWord *p;
    int i;
    unsigned int id;
    i = 0;
    if (i < gOv002_CardList.count) {
        p = gOv002_CardListCards;
        do {
            if (Ov002_AiIsListCardSelected(i) == 0) {
                id = p->id;
                if (Ov002_AiHasCardInHandOrField(arg, id) == 0) {
                    if (Card_GetDeckLimit(id) <= 1)
                        return i;
                }
            }
            i++;
            p++;
        } while (i < gOv002_CardList.count);
    }
    return -1;
}
