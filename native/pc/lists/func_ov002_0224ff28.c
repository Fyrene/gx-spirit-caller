#include "../list_owner.h"
#include "game/ov002_duel.h"


extern unsigned int Card_GetType(int id);
extern unsigned int Card_GetIcon(int id);
extern int Ov002_CanActivateEffect(void *p, void *q);
extern void Ov002_AddToCardList(int player, int kind, int idx);

void func_ov002_0224ff28(int player, int unused1, int unused2) {
    (void)unused1;
    (void)unused2;
    unsigned char indices[80];
    void *previous;
    int i;
    int id;
    int count;
    Ov002CardWord *row;
    Ov002Player *base;
    count = 0;
    if (data_ov002_022ce288.depth != 0)
        previous = (char *)pc_list_owner() - 0x18;
    else
        previous = 0;
    i = 0;
    if (data_ov002_022cf16c.players[player & 1].graveCount > (unsigned)i) {
        row = data_ov002_022cf16c.players[player & 1].grave;
        base = &data_ov002_022cf16c.players[player & 1];
        do {
            id = row[i].id;
            if (Card_GetType(id) == 0x17 && Card_GetIcon(id) == 0) {
                pc_list_owner()->id = id;
                if (Ov002_CanActivateEffect(pc_list_owner(), previous) != 0) {
                    indices[count++] = i;
                }
            }
            i++;
        } while ((unsigned)i < base->graveCount);
    }
    for (i = 0; i < count; i++) {
        Ov002_AddToCardList(player, 14, indices[i]);
    }
    pc_list_owner()->id = 0x1935;
}
