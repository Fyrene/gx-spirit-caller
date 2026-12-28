#include "dispatch.h"
#include "battle/move.h"
#include <string.h>
u32 Ov002_MoveSlotsByEffect(Card021c1e44 *, u32, int, int);
_Static_assert(offsetof(PcTrigger, rest) == sizeof(Card021c1e44), "EUR move descriptor prefix");
/* FindCard tags 12..15 and its 0x1000 miss still use the EUR
 * 20-byte stride. Those reads fall in the hand, outside slots[]. */
_Static_assert(offsetof(Ov002Player, hand) == 0x120 && sizeof(Ov002CardWord) == 4 &&
               sizeof(Ov002Slot) == 20, "EUR trap destination");
static int occupied(const Ov002Player *row, unsigned dest) {
    if (dest < 12) return row->slots[dest].card.id != 0;
    if (dest > 16) return 1;
    return row->hand[(dest - 12) * 5].id != 0;
}
static int move_trap(PcTrigger *source, int player, int slot, int kind, int flags) {
    Card021c1e44 card;
    memcpy(&card, source, sizeof card);
    u32 mask = 1u << (slot + 16 * player);
    return (Ov002_MoveSlotsByEffect(&card, mask, kind, flags) & mask) != 0;
}
extern unsigned int Card_GetIcon(int id);
extern int Ov002_GetSlotEffectValue(int arg0, int arg1, int arg2);
extern int Ov002_IsTrapMonster(int a0, int a1);
extern int Ov002_FindFreeSpellZone(int self);
extern void Ov002_QueueAddSlotEffect(int arg0, int arg1, unsigned short arg2, int arg3,
                                     unsigned short arg4);
extern void Ov002_QueueRemoveSlotEffect(int a, int b, int c, int d);
extern int Ov002_SendSlotToGraveByCardId(int p, int slot, int q, u16 v);
extern void Ov002_QueueSetSlotFlag(int a, int b, int c, int d);
int func_ov002_022555a4(void) {
    int i, player, j, id, pair, dest;
    for (i = 0; i < 2; i++) {
        player = data_ov002_022cf16c.turnPlayer ^ i;
        Ov002Player *row = &data_ov002_022cf16c.players[player & 1];
        for (j = 0; j < 5; j++) {
            Ov002Slot *p = &row->slots[j];
            id = p->card.id;
            if (Ov002_IsTrapMonster(player, j)) {
                pair = Ov002_GetSlotEffectValue(player, j, 0x1472);
                if ((u8)pair == player) {
                    PcTrigger n = {0};
                    dest = (u8)((u16)pair >> 8);
                    n.index = p->card.index * 2 + p->card.player;
                    n.side = (u16)player;
                    n.slot = (u16)j;
                    n.id = id;
                    n.mode = 1;
                    if (occupied(row, dest)) {
                        move_trap(&n, player, j, 14, 2);
                        return 1;
                    }
                    if (p->active == 0) {
                        move_trap(&n, player, j, dest, 0);
                        Ov002_QueueSetSlotFlag(player, dest, 20, 1);
                        return 1;
                    }
                    if ((p->flags >> 6) & 1) {
                        if (Card_GetIcon(id) == 4)
                            move_trap(&n, player, j, dest, 0);
                        else
                            Ov002_SendSlotToGraveByCardId(player, j, 0, 0);
                        return 1;
                    }
                } else {
                    Ov002_QueueRemoveSlotEffect(player, j, 0x1472, 1);
                    Ov002_QueueAddSlotEffect(
                        player, j, 0x1472, 5,
                        (u16)((u8)player | ((u8)(Ov002_FindFreeSpellZone(player) < 0
                                                     ? 0
                                                     : Ov002_FindFreeSpellZone(player))
                                            << 8)));
                }
            }
        }
    }
    return 0;
}
