#include "game/ov002_duel_bytes.h"
#include "ov002_core.h"

extern int gOv002_Duel_GraveCount[];

struct Entry0224fad8 {
    unsigned pad : 15;
    unsigned flag2 : 2;
    unsigned rest : 15;
};

void Ov002_ListCardsForFusionRecovery(int player, int unused1, int unused2) {
    (void)unused1;
    (void)unused2;
    int b0 = player & 1;
    unsigned int idx = 0;
    unsigned int cnt = *(unsigned int *)((char *)gOv002_Duel_GraveCount + b0 * 0x868);
    if (cnt > idx) {
        struct Entry0224fad8 *row = (struct Entry0224fad8 *)((char *)gOv002_Duel + b0 * 0x868 + 0x418);
        char *base = (char *)gOv002_Duel + b0 * 0x868;
        do {
            if (row->flag2 != 0) {
                Ov002_AddToCardList(player, 14, idx);
            }
            idx++;
            row++;
        } while (idx < *(unsigned int *)(base + 0x14));
    }
}
