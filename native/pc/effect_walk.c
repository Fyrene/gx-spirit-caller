#include "effect_walk.h"

Ov002Node *Ov002_FindSlotNodeWhere(u32 side, u32 slot, PcEffectVisitor visit, void *context)
{
    Ov002Duel *duel=&gOv002_Duel;
    u16 index=duel->players[side&1].slots[slot].chain;
    while (index) {
        Ov002Node *node=&duel->nodes[index];
        index=node->next;
        if (visit(node,context)) return node;
    }
    return 0;
}

int Ov002_KeepLowestSteelScorpionValue(Ov002Node *node, void *context)
{
    int *minimum=context;
    if (node->pair==0x1130 && *minimum>=node->value) *minimum=node->value;
    return 0;
}

int Ov002_GetLowestSteelScorpionValue(int side, int slot)
{
    int minimum=0x10000;
    Ov002_FindSlotNodeWhere(side,slot,Ov002_KeepLowestSteelScorpionValue,&minimum);
    return (u16)minimum;
}
