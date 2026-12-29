#include "game/ov002_duel.h"

void Ov002_UpdateEffectNode(int a, int b, int index, int kind, int value)
{
    (void)a;
    (void)b;
    Ov002Node *n = &gOv002_Duel.nodes[index];
    if (kind == 0) {
        n->unk2 = 0;
        n->pair = 0;
        kind = 1;
    } else if (n->kind >= 6 && kind < 6) {
        int owner = (unsigned char)n->pair;
        int card = (n->pair >> 8) & 0xff;
        n->pair = gOv002_Duel.players[owner & 1].slots[card].card.id;
    }
    n->kind = (u16)kind;
    n->value = value;
}
