#include <stddef.h>
#include "departure.h"

Ov002Node *Ov002_FindNodeWhereFromSlot(Ov002Slot *self, PcEffectVisitor visit, void *context)
{
    u16 index = self->chain;
    while (index) {
        Ov002Node *node = &gOv002_Duel.nodes[index];
        index = node->next;
        if (visit(node, context)) return node;
    }
    return NULL;
}
