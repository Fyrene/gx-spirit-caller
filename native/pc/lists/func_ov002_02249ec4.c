#include "game/ov002_duel_bytes.h"
#include "ov002_core.h"

extern int Card_IsMonster(int id);
extern char gOv002_Duel_GraveCount[];

struct Ov002Slot418 {
    unsigned id : 13;
    unsigned _pad0 : 4;
    unsigned flagA : 1;
    unsigned _pad1 : 2;
    unsigned flagB : 1;
    unsigned _pad2 : 11;
};

void Ov002_ListCardsForBattleLossesThisTurn(int player, int unused1, int unused2) {
    (void)unused1;
    (void)unused2;
    int b0;
    unsigned int idx;
    unsigned int cnt;
    b0 = player & 1;
    idx = 0;
    cnt = *(unsigned int *)((char *)gOv002_Duel_GraveCount + b0 * 0x868);
    if (cnt > idx) {
        struct Ov002Slot418 *row = (struct Ov002Slot418 *)((char *)gOv002_Duel + b0 * 0x868 + 0x418);
        char *base = (char *)gOv002_Duel + b0 * 0x868;
        do {
            if (Card_IsMonster(row->id) != 0) {
                if (row->flagA) {
                    if (!row->flagB) {
                        Ov002_AddToCardList(player, 14, idx);
                    }
                }
            }
            idx++;
            row++;
        } while (idx < *(unsigned int *)(base + 0x14));
    }
}
