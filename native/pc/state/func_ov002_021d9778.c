#include "departure.h"

extern int Ov002_TryTriggerEffect(int, int, int);

int Ov002_TryTriggerLinkedNitroUnit(Ov002Node *node, void *context)
{
    const DepartureEvent *event = context;
    if (node->kind == 10) {
        unsigned player = (u8)node->pair;
        unsigned row = node->pair >> 8;
        if (player != event->b.side) {
            const Ov002CardWord *card = &gOv002_Duel.players[player & 1].slots[row].card;
            if (card->id == 0x18d1)
                Ov002_TryTriggerEffect((player << 31) | 0x2c4e18d1, card->index * 2 + card->player, event->raw);
        }
    }
    return 0;
}
