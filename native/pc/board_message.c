/* Native message owner for 022b809c, 022b8424 and 022b8430. */
#include "board_message.h"
#include <stddef.h>

_Static_assert(offsetof(BoardMessage,flag)+8==offsetof(BoardMessage,mode),"round transition guard");
_Static_assert(sizeof(BoardCard)==2 && offsetof(BoardMessage, mode)==0xc54+8 &&
               offsetof(BoardMessage, from)==0xc8c+8 && offsetof(BoardMessage, offsets)==0xd00+8 &&
               offsetof(BoardMessage, effects)==0xd50+8 && sizeof(BoardMessage)==0xd98,
               "board message layout");
extern int Ov002_GetDuelEffectPosition(char *, int, int, int, void *);

static int same_place(BoardCard a, BoardCard b)
{
    return a.side == b.side && a.slot == b.slot;
}
static void locate(BoardMessage *msg, BoardCard card, int position[3])
{
    Ov002_GetDuelEffectPosition((char *)msg, card.side, card.slot, card.index, position);
}
int Ov002_SetDuelEffectLocations(BoardMessage *msg, BoardCard first, BoardCard second)
{
    msg->source = first;
    locate(msg, first, msg->from);
    msg->destination = second;
    locate(msg, second, msg->to);
    return 1;
}
int Ov002_SetDuelEffectCard(BoardMessage *owner, int id)
{
    owner->card_id = id;
    return 1;
}
void pc_set_message(BoardMessage *msg, int mode, int value, const BoardCard cursor[2],
                    CloseBoardEffect close_effect)
{
    msg->mode = mode;
    msg->value = value;
    msg->step = msg->timer = 0;
    const BoardCard *card = NULL;
    switch (mode) {
    case 1: case 2: case 3: case 4: case 6: case 7: case 8: case 9:
    case 11: case 13: case 20: case 21: case 22:
        card = cursor;
        break;
    case 5: case 10: case 14:
        card = cursor + 1;
        break;
    case 12:
        card = &msg->source;
        break;
    }
    if (card) {
        msg->selected = *card;
        locate(msg, *card, msg->position);
    }
    if (mode == 1) msg->special = value == 2;
    if (mode == 8)
        msg->overlap = same_place(msg->selected,msg->active[0]) ||
                       same_place(msg->selected,msg->active[1]);
    else if (mode != 3) msg->overlap = 0;
    if (mode == 12) msg->duration = 10;
    if (mode == 13) msg->variant = (uint32_t)value >> 24;
    unsigned side = msg->source.side;
    if (((mode == 10 || mode == 9 || mode == 7 || mode == 12) &&
         same_place(msg->source,msg->active[side])) || mode == 17) {
        if (msg->effects[side]) {
            if (msg->effects[side] != (void *)(intptr_t)-1) {
                close_effect(msg->effects[side]);
                msg->effects[side] = (void *)(intptr_t)-1;
            }
            msg->active[side].side = side;
            msg->active[side].slot = 31;
            msg->previous[side].side = side;
            msg->previous[side].slot = msg->source.slot;
        }
    }
    msg->waiting = 0;
}

#include <string.h>
extern char data_ov002_022d1910[];
/* 022b809c. The source cursor is packed. The destination owns two
 * host script pointers before the message state. */
int pc_board_request(BoardMessage *owner, int mode, int value, CloseBoardEffect close_effect) {
    BoardCard cursor[2];
    memcpy(cursor, data_ov002_022d1910 + 0x90, sizeof cursor);
    pc_set_message(owner, mode, value, cursor, close_effect);
    return 1;
}
