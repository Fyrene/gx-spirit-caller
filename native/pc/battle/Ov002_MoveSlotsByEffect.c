#include "move.h"
extern int Ov002_CountEnabledSlotLinksById(int a, int b, int c);
extern int Ov002_SlotHasEffect(int a, int b, int c);
extern void Ov002_MarkLeavingSlots(int a, int b, int c, int d, int e);
extern int Ov002_QueueSlotDeparture(int a, int b, int c, int d, int e);
extern int Card_IsFusion(int unused0);
extern int Ov002_UpdateDisabledSlotEffects(void);
extern int Ov002_GetRemoveInsteadMask(void);
extern void Ov002_BeginEventGroup(void);
extern void Ov002_EndEventGroup(void);
u32 Ov002_MoveSlotsByEffect(Card021c1e44 *arg, u32 mask, int kind, int flags)
{
    int i, side, j;
    u32 selected, excluded;
    int bit;
    u32 saved;
    int base;
    int position;
    Ov002Slot *slot;
    int player, index;
    saved = gOv002_Duel.leavingSlots;
    selected = Ov002_FilterMovableSlots(arg, mask, kind, (flags & 2) != 0);
    excluded = 0;

    if (flags & 2) {
        for (i = 0; i < 2; i++) {
            side = gOv002_Duel.turnPlayer ^ i;
            base = side << 4;
            for (j = 0, bit = base; j <= 4; bit++, j++) {
                if (selected & (1 << bit)) {
                    if (Ov002_CountEnabledSlotLinksById(side, j, 0x1825) != 0)
                        excluded |= 1 << bit;
                }
            }
            if (arg->f0 != 0) {
                for (bit = 5, j = base + 5; bit <= 10; j++, bit++) {
                    if (selected & (1 << j)) {
                        if (Ov002_SlotHasEffect(side, bit, 0x1513) != 0)
                            excluded |= 1 << j;
                    }
                }
            }
        }
    }
    for (i = 0; i < 2; i++) {
        j = gOv002_Duel.turnPlayer ^ i;
        for (bit = 0, side = j << 4; bit <= 10; side++, bit++) {
            if (selected & (1 << side))
                Ov002_MarkLeavingSlots(j, bit, flags, arg->f0, j != arg->flag0);
        }
    }
    if (gOv002_Duel.leavingSlots != 0) {
        Ov002_UpdateDisabledSlotEffects();
        gOv002_Duel.removeInstead = Ov002_GetRemoveInsteadMask();
        Ov002_BeginEventGroup();
        gOv002_Duel.leavingSlots = saved | (selected ^ excluded);
        for (i = 0; i < 2; i++) {
            Ov002Player *row;
            player = gOv002_Duel.turnPlayer ^ i;
            row = &gOv002_Duel.players[player & 1];
            position = player << 4;
            slot = row->slots;
            for (index = 0; index <= 10; position++, slot++, index++) {
                if (selected & (1 << position)) {
                    int code;
                    if (Card_IsFusion(slot->card.id) != 0 && (kind == 11 || kind == 13))
                        code = 12;
                    else
                        code = kind;
                    gOv002_Duel.leavingSlots &= ~(1 << position);
                    Ov002_QueueSlotDeparture(player, index, code, flags + (player != (arg->flag0 ^ arg->flag14)) + 0x10000, arg->f0);
                }
            }
        }
        Ov002_EndEventGroup();
    }
    return gOv002_Duel.leavingSlots ^ saved;
}
