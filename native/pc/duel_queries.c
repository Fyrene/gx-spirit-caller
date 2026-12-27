/* Overlay 2 hand, monster and effect predicates. Keep the original
 * indices in the chains, returning native pointers only to callers. */
#include "duel_commands.h"
#include "outcome.h"

int Ov002_CountInHand(int player, int id)
{
    const Ov002Player *p = &data_ov002_022cf16c.players[player & 1];
    int count = 0;
    for (u32 i = 0; i < p->handCount; ++i)
        if (Card_HasSameName(p->hand[i].id, id))
            ++count;
    return count;
}

int Ov002_CountMonsters(int player)
{
    const Ov002Player *p = &data_ov002_022cf16c.players[player & 1];
    int count = 0;
    for (int i = 0; i < 5; ++i)
        if (p->slots[i].card.id)
            ++count;
    return count;
}

int func_ov002_021b025c(int player)
{
    if (Ov002_CountInHand(player, 0xfb7) == 0) return 0;
    if (Ov002_CountInHand(player, 0xfb8) == 0) return 0;
    if (Ov002_CountInHand(player, 0xfb9) == 0) return 0;
    if (Ov002_CountInHand(player, 0xfba) == 0) return 0;
    return Ov002_CountInHand(player, 0xfbb) != 0;
}

static int chain_start(int player, int slot)
{
    return data_ov002_022cf16c.players[player & 1].slots[slot].chain;
}

int Ov002_SlotHasEffect(int player, int slot, int id)
{
    return func_ov002_021b3c10(chain_start(player, slot), id) != 0;
}

Ov002Node *func_ov002_021b3c5c(int index, int id, int kind)
{
    while (index) {
        Ov002Node *node = &data_ov002_022cf16c.nodes[index];
        if (node->kind < 6 && node->pair == id && node->kind == kind)
            return node;
        index = node->next;
    }
    return 0;
}

int func_ov002_021b4054(int player, int slot, int id, int kind)
{
    return func_ov002_021b3c5c(chain_start(player, slot), id, kind) != 0;
}

int func_ov002_021b4160(int player, int slot, int id, int kind)
{
    const Ov002Node *node = func_ov002_021b3c5c(chain_start(player, slot), id, kind);
    return node ? node->value : -1;
}
