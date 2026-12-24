/* Local branch of 02244fe4. The two indexed tables in the original
 * share storage with first and value and use one-based indices. */
#include "reaction_step.h"

void pc_queue_reaction(PcReactions *queue, int turn_player, int kind, u32 value)
{
    if (queue->blocked)
        return;
    if (queue->active) {
        if (queue->count < REACTION_LIMIT)
            ++queue->count;
    } else {
        queue->count = 1;
        ++queue->batches;
    }
    /* A full queue replaces its last item. */
    queue->kind[queue->count - 1] = (u8)kind;
    queue->value[queue->count - 1] = value;
    queue->player = (kind == 3 || kind == 4 || kind == 0x17) ? 1 - turn_player : turn_player;
    queue->step = 0;
    queue->running = 1;
    queue->result = 0;
}

/* 022465d4, step 50. The side is a number even on 64-bit machines. */
void pc_next_responder(PcReactions *queue, int turn_player)
{
    queue->player = 1 - queue->player;
    if (queue->player != turn_player) {
        queue->step = 0;
    } else {
        queue->count = 0;
        queue->running = 0;
    }
}

/* The original 02245100 packet has one count and three words per item.
 * The sender supplies the message code separately. */
unsigned pc_reaction_payload(const PcReactions *queue, u16 words[1 + 3 * REACTION_LIMIT])
{
    unsigned pos = 0;
    words[pos++] = (u16)queue->count;
    for (u32 i = 0; i < queue->count; ++i) {
        words[pos++] = queue->kind[i];
        words[pos++] = (u16)queue->value[i];
        words[pos++] = (u16)(queue->value[i] >> 16);
    }
    return pos;
}

/* Mode 2 of 0229f9a4, before allocating or touching a window. */
int pc_offer_message(int preference, unsigned options)
{
    int side = (preference == 2) - (preference == 3);
    return !((side < 0 && options < 3) || (side <= 0 && options < 2));
}
