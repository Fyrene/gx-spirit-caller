#include "game/ov002_duel_bytes.h"
#include "ov002_core.h"

extern int Card_IsMonster(int id);
extern int Card_GetFrame(int id);
extern int Card_GetType(int id);
extern unsigned int Card_GetLevel(int id);
extern int Ov002_CanSpecialSummonFromGrave(int a, int b, int c);
extern char gOv002_Duel_GraveCount[];

void Ov002_ListCardsForSpiritOfThePharaoh(int player, int arg1, int unused2) {
    (void)unused2;
    int b0 = player & 1;
    unsigned int idx = 0;
    unsigned int cnt = *(unsigned int *)((char *)gOv002_Duel_GraveCount + b0 * 0x868);
    if (cnt > idx) {
        int id;
        char *base = (char *)gOv002_Duel + b0 * 0x868;
        Ov002CardWord *row = (Ov002CardWord *)((char *)gOv002_Duel + b0 * 0x868 + 0x418);
        do {
            id = row->id;
            if (Card_IsMonster(id) != 0) {
                if (Card_GetFrame(id) == 0) {
                    if (Card_GetType(id) == Card_GetType(arg1)) {
                        if ((int)Card_GetLevel(id) <= 2) {
                            if (Ov002_CanSpecialSummonFromGrave(player, player, idx) != 0) {
                                Ov002_AddToCardList(player, 14, idx);
                            }
                        }
                    }
                }
            }
            idx++;
            row++;
        } while (idx < *(unsigned int *)(base + 0x14));
    }
}
