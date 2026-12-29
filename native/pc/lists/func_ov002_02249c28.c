#include "game/ov002_duel_bytes.h"
int Ov002_CanSpecialSummonFromGrave(int,int,int);
#include "ov002_core.h"

extern int Card_IsMonster(int id);
extern char gOv002_Duel_GraveCount[];

struct Ov002Slot418 {
    unsigned id : 13;
    unsigned lo : 1;
    unsigned _pad1 : 8;
    unsigned hi : 8;
    unsigned _pad2 : 2;
};

void Ov002_ListCardsForOtherGraveRevival(int player, int unused, int val) {
    (void)unused;
    int b0;
    unsigned int idx;
    unsigned int cnt;
    unsigned int x;
    b0 = player & 1;
    idx = 0;
    cnt = *(unsigned int *)((char *)gOv002_Duel_GraveCount + b0 * 0x868);
    if (cnt > idx) {
        struct Ov002Slot418 *row = (struct Ov002Slot418 *)((char *)gOv002_Duel + b0 * 0x868 + 0x418);
        char *base = (char *)gOv002_Duel + b0 * 0x868;
        do {
            if (Card_IsMonster(row->id) != 0 && Ov002_CanSpecialSummonFromGrave(player, player, idx) != 0) {
                x = row->hi * 2 + row->lo;
                if ((unsigned)val != x) {
                    Ov002_AddToCardList(player, 14, idx);
                }
            }
            idx++;
            row++;
        } while (idx < *(unsigned int *)(base + 0x14));
    }
}
