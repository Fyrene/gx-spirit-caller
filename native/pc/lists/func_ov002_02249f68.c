#include "game/ov002_duel.h"

typedef struct Node {
    u16 f0;
    u16 f2;
    u16 f4;
    u16 f6;
} Node;

extern Node gOv002_Duel_EffectNodes[];

extern int Ov002_FindInGrave(int a, int b);
extern int Ov002_CanSpecialSummonFromGrave(int a, int b, int c);
extern void Ov002_AddToCardList(int a, int b, int c);

void Ov002_ListCardsForRevivableFusionMaterials(int self, int unused, int idx)
{
    (void)unused;
    int r;
    Node *tbl;
    u32 n;
    Ov002Player *base;

    n = gOv002_Duel.records[idx].unk2;
    if (n == 0) {
        return;
    }
    base = &gOv002_Duel.players[self & 1];
    tbl = gOv002_Duel_EffectNodes;
    do {
        Node *p = &tbl[n];
        n = p->f6;
        if ((((u32)(p->f2 << 28)) >> 28) < 6 && p->f0 == 0x12e5) {
            r = Ov002_FindInGrave(self, p->f4);
            if (r >= 0) {
                if (Ov002_CanSpecialSummonFromGrave(self, self, r) != 0) {
                    if ((base->grave[r].unk15) != 0) {
                        Ov002_AddToCardList(self, 14, r);
                    }
                }
            }
        }
    } while (n != 0);
}
