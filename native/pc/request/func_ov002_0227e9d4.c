#include "../card_list.h"
extern Ov002CardWord gOv002_CardListCards[];
#include "game/ov002_duel.h"

extern int Ov002_GetSlotCardId(int player, int index);
extern int Card_IsFusionSubstitute(int arg0);
extern int Ov002_AiGetElementalHeroIndex(int a);
extern int Ov002_AiIsListCardSelected(int unused0);
extern int Ov002_AiFindUnselectedCardById(int target);
int Ov002_AiPickElementalHeroPartner(int player) {
    int owned[9], available[9];
    int special = 0;
    int i, id;
    unsigned j;
    Ov002CardWord *entry;
    for (j = 0; j < 9; j++) {
        available[j] = 0;
        owned[j] = 0;
    }
    for (i = 0; i <= 4; i++) {
        id = Ov002_GetSlotCardId(player, i);
        special |= Card_IsFusionSubstitute(id);
        owned[Ov002_AiGetElementalHeroIndex(id)] = 1;
    }
    j = 0;
    if (j < gOv002_Duel.players[player & 1].handCount) {
        entry = gOv002_Duel.players[player & 1].hand;
        do {
            id = entry->id;
            special += Card_IsFusionSubstitute(id);
            owned[Ov002_AiGetElementalHeroIndex(id)] = 1;
            j++;
            entry++;
        } while (j < gOv002_Duel.players[player & 1].handCount);
    }
    for (j = 0; j < (unsigned)gOv002_CardList.count; j++) {
        if (Ov002_AiIsListCardSelected(j) == 0)
            available[Ov002_AiGetElementalHeroIndex(gOv002_CardListCards[j].id)] = 1;
    }
    if (special && available[4])
        return Ov002_AiFindUnselectedCardById(0x18a9);
    if (special + owned[7] && available[6])
        return Ov002_AiFindUnselectedCardById(0x194d);
    if (special + owned[6] && available[7])
        return Ov002_AiFindUnselectedCardById(0x194e);
    if (special + owned[1] + owned[5] >= 2 && available[4])
        return Ov002_AiFindUnselectedCardById(0x18a9);
    if (special + owned[4] + owned[5] >= 2 && available[1])
        return Ov002_AiFindUnselectedCardById(0x18a6);
    if (special + owned[1] + owned[4] >= 2 && available[5])
        return Ov002_AiFindUnselectedCardById(0x18f9);
    if (special + owned[2] && available[1])
        return Ov002_AiFindUnselectedCardById(0x18a6);
    if (special + owned[1] && available[2])
        return Ov002_AiFindUnselectedCardById(0x18a7);
    if (special + owned[3] && available[4])
        return Ov002_AiFindUnselectedCardById(0x18a9);
    if (special + owned[4] && available[3])
        return Ov002_AiFindUnselectedCardById(0x18a8);
    return -1;
}
