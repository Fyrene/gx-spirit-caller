#include <stddef.h>
#include "departure.h"

Ov002Node *func_ov002_021b4354(Ov002Slot *self, PcEffectVisitor visit, void *context)
{
    u16 index = self->chain;
    while (index) {
        Ov002Node *node = &data_ov002_022cf16c.nodes[index];
        index = node->next;
        if (visit(node, context)) return node;
    }
    return NULL;
}
