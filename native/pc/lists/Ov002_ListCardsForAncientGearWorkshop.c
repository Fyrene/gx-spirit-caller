#include "game/ov002_duel_bytes.h"
#include "ov002_core.h"

extern int Card_IsMonster(int id);
extern int Card_IsAncientGear(int id);
extern char gOv002_Duel_GraveCount[];

void Ov002_ListCardsForAncientGearWorkshop(int player, int unused1, int unused2) {
    (void)unused1;
    (void)unused2;
    int b0;
    unsigned int idx;
    unsigned int cnt;
    b0 = player & 1;
    idx = 0;
    cnt = *(unsigned int *)((char *)gOv002_Duel_GraveCount + b0 * 0x868);
    if (cnt > idx) {
        Ov002CardWord *row = (Ov002CardWord *)((char *)gOv002_Duel + b0 * 0x868 + 0x418);
        char *base = (char *)gOv002_Duel + b0 * 0x868;
        do {
            int id = row->id;
            if (Card_IsMonster(id) != 0) {
                if (Card_IsAncientGear(id) != 0) {
                    Ov002_AddToCardList(player, 14, idx);
                }
            }
            idx++;
            row++;
        } while (idx < *(unsigned int *)(base + 0x14));
    }
}
