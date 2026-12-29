#include "game/ov002_duel_bytes.h"
int Ov002_IsSummonTypeAndAttributeAllowed(int,int);
#include "ov002_core.h"

extern int Card_IsMonster(int id);
extern int Card_IsSpecialSummonOnly(int id);
extern char gOv002_Duel_GraveCount[];

struct Ov002Slot418 {
    unsigned id : 13;
    unsigned _p0 : 1;
    unsigned lo : 1;
    unsigned _pad : 17;
};

void Ov002_ListCardsForOpponentGraveByAttribute(int player, int unused1, int unused2) {
    (void)unused1;
    (void)unused2;
    unsigned int idx = 0;
    struct Ov002Slot418 *row;
    char *base;
    int opp = 1 - player;
    int b0 = opp & 1;
    if (*(unsigned int *)((char *)gOv002_Duel_GraveCount + b0 * 0x868) > idx) {
        base = (char *)gOv002_Duel + b0 * 0x868;
        row = (struct Ov002Slot418 *)(base + 0x418);
        do {
            int id = row->id;
            if (Card_IsMonster(id) != 0 && Ov002_IsSummonTypeAndAttributeAllowed(player, id) != 0) {
                if (Card_IsSpecialSummonOnly(id) == 0 || row->lo != 0) {
                    Ov002_AddToCardList(opp, 14, idx);
                }
            }
            idx++;
            row++;
        } while (idx < *(unsigned int *)(base + 0x14));
    }
}
