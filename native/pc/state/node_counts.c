#include "game/ov002_duel.h"

int func_ov002_021b3d7c(int node, int id, int kind)
{
    int count = 0;
    while (node) {
        const Ov002Node *entry = &data_ov002_022cf16c.nodes[node];
        if (entry->kind < 6 && entry->pair == id && entry->kind == kind)
            ++count;
        node = entry->next;
    }
    return count;
}

extern int func_ov002_021b3dd0(u32, u16, u16);

int func_ov002_021b3e5c(int player, int slot, int id, int kind)
{
    return func_ov002_021b3d7c(data_ov002_022cf16c.players[player & 1].slots[slot].chain, id, kind);
}

int func_ov002_021b3e94(int player, int slot, int id, int value)
{
    return func_ov002_021b3dd0(data_ov002_022cf16c.players[player & 1].slots[slot].chain, id, value);
}
