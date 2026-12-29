#include "game/ov002_duel_bytes.h"
#include "ov002_core.h"

extern int Card_HasToonName(int id);

void Ov002_ListCardsForToonTableOfContents(int player, int unused1, int unused2) {
    (void)unused1;
    (void)unused2;
    int b0 = player & 1;
    unsigned int idx = 0;
    unsigned int cnt = *(unsigned int *)((char *)gOv002_Duel_DeckCount + b0 * 0x868);
    if (cnt > idx) {
        Ov002CardWord *row = (Ov002CardWord *)((char *)gOv002_Duel + b0 * 0x868 + 0x260);
        char *base = (char *)gOv002_Duel + b0 * 0x868;
        do {
            int id = row->id;
            if (Card_HasToonName(id) != 0) {
                Ov002_AddToCardList(player, 13, idx);
            }
            idx++;
            row++;
        } while (idx < *(unsigned int *)(base + 0x10));
    }
}
