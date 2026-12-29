#include "game/ov002_duel_bytes.h"
#include "ov002_core.h"

extern int gOv002_Duel_RemovedCounts[];
extern int Card_IsMonster(int x);
extern int Ov002_IsCardVisible(int a, int b, int c);

void Ov002_ListCardsForMiracleDig(int player, int unused1, int unused2) {
    (void)unused1;
    (void)unused2;
    int b0 = player & 1;
    unsigned int idx = 0;
    unsigned int cnt = *(unsigned int *)((char *)gOv002_Duel_RemovedCounts + b0 * 0x868);
    if (cnt > idx) {
        Ov002CardWord *row = (Ov002CardWord *)((char *)gOv002_Duel + b0 * 0x868 + 0x5d0);
        char *base = (char *)gOv002_Duel + b0 * 0x868;
        do {
            int id = row->id;
            if (Card_IsMonster(id) != 0 && Ov002_IsCardVisible(player, 15, idx) != 0) {
                Ov002_AddToCardList(player, 15, idx);
            }
            idx++;
            row++;
        } while (idx < *(unsigned int *)(base + 0x1c));
    }
}
