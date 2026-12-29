#include "game/ov002_duel_bytes.h"
#include "ov002_core.h"

extern int gOv002_Duel_GraveCount[];
extern int Card_IsMonster(int id);
extern int Card_GetLevel(int id);
extern int Ov002_CardHasAttribute(int id, int k);
extern int Ov002_CanSpecialSummonFromGrave(int a, int b, int c);

struct Entry0224fd94 {
    unsigned id : 13;
    unsigned lo : 1;
    unsigned mid : 8;
    unsigned hi : 8;
    unsigned rest : 2;
};

void Ov002_ListCardsForSpiritualEarthArtKurogane(int player, int unused, int other) {
    (void)unused;
    unsigned int idx = 0;
    int id;
    struct Entry0224fd94 *row;
    char *base;
    if (*(unsigned int *)((char *)gOv002_Duel_GraveCount + (player & 1) * 0x868) > idx) {
        row = (struct Entry0224fd94 *)((char *)gOv002_Duel + (player & 1) * 0x868 + 0x418);
        base = (char *)gOv002_Duel + (player & 1) * 0x868;
        do {
            id = row->id;
            if (Card_IsMonster(id) != 0 && Card_GetLevel(id) <= 4 && Ov002_CardHasAttribute(id, 5) != 0
                && other != row->hi * 2 + row->lo && Ov002_CanSpecialSummonFromGrave(player, player, idx) != 0) {
                Ov002_AddToCardList(player, 14, idx);
            }
            idx++;
            row++;
        } while (idx < *(unsigned int *)(base + 0x14));
    }
}
