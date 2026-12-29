/* Overlay 2 hand, monster and effect predicates. Keep the original
 * indices in the chains, returning native pointers only to callers. */
#include "duel_commands.h"
#include "outcome.h"

int Ov002_CountInHand(int player, int id)
{
    const Ov002Player *p = &gOv002_Duel.players[player & 1];
    int count = 0;
    for (u32 i = 0; i < p->handCount; ++i)
        if (Card_HasSameName(p->hand[i].id, id))
            ++count;
    return count;
}

int Ov002_CountMonsters(int player)
{
    const Ov002Player *p = &gOv002_Duel.players[player & 1];
    int count = 0;
    for (int i = 0; i < 5; ++i)
        if (p->slots[i].card.id)
            ++count;
    return count;
}

int Ov002_HasExodiaInHand(int player)
{
    if (Ov002_CountInHand(player, 0xfb7) == 0) return 0;
    if (Ov002_CountInHand(player, 0xfb8) == 0) return 0;
    if (Ov002_CountInHand(player, 0xfb9) == 0) return 0;
    if (Ov002_CountInHand(player, 0xfba) == 0) return 0;
    return Ov002_CountInHand(player, 0xfbb) != 0;
}

static int chain_start(int player, int slot)
{
    return gOv002_Duel.players[player & 1].slots[slot].chain;
}

int Ov002_SlotHasEffect(int player, int slot, int id)
{
    return Ov002_FindEffectNode(chain_start(player, slot), id) != 0;
}

Ov002Node *Ov002_FindEffectNodeByKind(int index, int id, int kind)
{
    while (index) {
        Ov002Node *node = &gOv002_Duel.nodes[index];
        if (node->kind < 6 && node->pair == id && node->kind == kind)
            return node;
        index = node->next;
    }
    return 0;
}

int Ov002_SlotHasEffectKind(int player, int slot, int id, int kind)
{
    return Ov002_FindEffectNodeByKind(chain_start(player, slot), id, kind) != 0;
}

int Ov002_GetSlotEffectValueByKind(int player, int slot, int id, int kind)
{
    const Ov002Node *node = Ov002_FindEffectNodeByKind(chain_start(player, slot), id, kind);
    return node ? node->value : -1;
}
