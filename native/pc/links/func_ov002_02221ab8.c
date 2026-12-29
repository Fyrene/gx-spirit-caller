#include "effect_walk.h"
#include "duel_trigger.h"

extern void Ov002_QueueGainLifePoints(int, int);

int Ov002_QueueHalfLifeGainFrom14C0Node(Ov002Node *node, void *context) {
    const PcTrigger *self = context;
    if (node->pair == 0x14c0 && node->unk2 == 0)
        Ov002_QueueGainLifePoints(self->side, node->value >> 1);
    return 0;
}
