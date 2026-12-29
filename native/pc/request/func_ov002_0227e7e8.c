#include "../card_list.h"
extern Ov002CardWord gOv002_CardListCards[];
/* Ov002_AiFindMissingPriorityOrLimitedCard: scan gOv002_CardListCards slots (count at
 * gOv002_CardList+0xc, same precheck/for-loop idiom as
 * Ov002_AiFindUnselectedCardById), skipping any index for which Ov002_AiIsListCardSelected
 * returns nonzero. For the first surviving slot whose id fails the
 * Ov002_AiHasCardInHandOrField self-query, return its index if either
 * Ov002_AiIsPriorityCard(id,0) is nonzero or Card_GetDeckLimit(id) < 3. Returns -1
 * if no index qualifies. */

extern int Ov002_AiIsListCardSelected(int index);
extern int Ov002_AiHasCardInHandOrField(int player, int id);
extern int Ov002_AiIsPriorityCard(int id, int b);
extern int Card_GetDeckLimit(int id);

int Ov002_AiFindMissingPriorityOrLimitedCard(int player) {
    int index;
    for (index = 0; index < gOv002_CardList.count; index++) {
        int id;
        if (Ov002_AiIsListCardSelected(index) != 0)
            continue;
        id = gOv002_CardListCards[index].id;
        if (Ov002_AiHasCardInHandOrField(player, id) != 0)
            continue;
        if (Ov002_AiIsPriorityCard(id, 0) != 0)
            return index;
        if (Card_GetDeckLimit(id) < 3)
            return index;
    }
    return -1;
}
