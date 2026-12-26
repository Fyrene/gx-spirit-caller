#include "departure.h"

extern int func_ov002_021e30b4(int, int, int);

int func_ov002_021d9778(Ov002Node *node, void *context)
{
    const DepartureEvent *event = context;
    if (node->kind == 10) {
        unsigned player = (u8)node->pair;
        unsigned row = node->pair >> 8;
        if (player != event->b.side) {
            const Ov002CardWord *card = &data_ov002_022cf16c.players[player & 1].slots[row].card;
            if (card->id == 0x18d1)
                func_ov002_021e30b4((player << 31) | 0x2c4e18d1, card->index * 2 + card->player, event->raw);
        }
    }
    return 0;
}
