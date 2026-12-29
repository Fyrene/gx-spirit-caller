#include "game/ov002_duel.h"

extern int Ov002_SlotHasEffectKind(int arg0, int arg1, int arg2, int arg3);
extern int Ov002_FindInHand(int a, int b);
extern void Ov002_QueueUpdateEffectNodeToClear(int arg0, int arg1, int unused2, int unused3);
extern void Ov002_QueueShowCardEffect(int arg0, int arg1);
int Ov002_ApplyCrushCardVirus(void) {
    int result = 0;
    int player;
    u32 node;
    Ov002Node *p;
    int index;
    int i;
    for (i = 0; i < 2; i++) {
        player = gOv002_Duel.turnPlayer ^ i;
        if (Ov002_SlotHasEffectKind(player, 11, 0x123b, 2)) {
            node = gOv002_Duel.players[player & 1].slots[11].chain;
            while (node != 0) {
                p = &gOv002_Duel.nodes[node];
                node = p->next;
                if (p->kind == 2 && p->pair == 0x123b) {
                    index = Ov002_FindInHand(player, p->value);
                    if (index >= 0) {
                        if (result == 0) {
                            Ov002_QueueShowCardEffect(1 - player, 0x123b);
                        }
                        Ov002_DestroyHandCard(player, index,
                                              &gOv002_Duel.players[player & 1].hand[index], 1);
                        result = 1;
                    }
                    Ov002_QueueUpdateEffectNodeToClear(player, 11, 0x123b, p->value);
                }
            }
        }
    }
    return result;
}
