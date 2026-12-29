#include "game/ov002_duel_bytes.h"
#include "ov002_core.h"

extern int Ov002_CanFuseFromHandOrField(int player, int id);
extern int Ov002_IsSummonTypeAndAttributeAllowed(int arg0, int arg1);

void Ov002_ListCardsForHandOrFieldFusion(int player, int unused1, int unused2) {
    (void)unused1;
    (void)unused2;
    int b0 = player & 1;
    unsigned int idx = 0;
    unsigned int cnt = *(unsigned int *)((char *)gOv002_Duel_ExtraCount + b0 * 0x868);
    if (cnt > idx) {
        Ov002CardWord *row = (Ov002CardWord *)((char *)gOv002_Duel + b0 * 0x868 + 0x3a0);
        char *base = (char *)gOv002_Duel + b0 * 0x868;
        do {
            int id = row->id;
            if (Ov002_CanFuseFromHandOrField(player, id) != 0 && Ov002_IsSummonTypeAndAttributeAllowed(player, id) != 0) {
                Ov002_AddToCardList(player, 12, idx);
            }
            idx++;
            row++;
        } while (idx < *(unsigned int *)(base + 0x18));
    }
}
