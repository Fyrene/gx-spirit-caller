#include "game/ov002_duel.h"

int Ov002_CountEffectNodesByKind(int node, int id, int kind)
{
    int count = 0;
    while (node) {
        const Ov002Node *entry = &gOv002_Duel.nodes[node];
        if (entry->kind < 6 && entry->pair == id && entry->kind == kind)
            ++count;
        node = entry->next;
    }
    return count;
}

extern int Ov002_CountEffectNodesByValue(u32, u16, u16);

int Ov002_CountSlotEffectsByKind(int player, int slot, int id, int kind)
{
    return Ov002_CountEffectNodesByKind(gOv002_Duel.players[player & 1].slots[slot].chain, id, kind);
}

int Ov002_CountSlotEffectsByValue(int player, int slot, int id, int value)
{
    return Ov002_CountEffectNodesByValue(gOv002_Duel.players[player & 1].slots[slot].chain, id, value);
}
