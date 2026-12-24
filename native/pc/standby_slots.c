/* 02253d2c and 02267f90 use the same slot and turn state as standby. */
#include "duel.h"
extern int func_ov002_021b34f4(int, int, int, int);
extern int Ov002_GetSlotCounterBelowLimit(int, int);
extern int Ov002_GetSlotType(int, int);
extern void Ov002_QueueAddSlotEffect(int, int, u16, int, u16);
extern void func_ov002_021d9144(int, int, int);
extern void Ov002_QueueCardActivation(int, int, int);
extern int func_ov002_021b9e00(int, int);

void func_ov002_02253d2c(int player, int slot, int skip)
{
    const Ov002Slot *source = &data_ov002_022cf16c.players[player & 1].slots[slot];
    if (!(source->flags & (1u << 5))) return;
    if (Ov002_GetSlotCounterBelowLimit(player, slot) >= 4) return;
    func_ov002_021d9144(player, slot, 1);
    if (skip || (source->flags & (1u << 6))) return;
    Ov002_QueueCardActivation(player, slot, source->card.index * 2 + source->card.player);
    u16 pair = (u8)player | ((u8)slot << 8);
    for (int i = 0; i < 2; ++i) {
        for (int j = 0; j < 5; ++j) {
            const Ov002Slot *target = &data_ov002_022cf16c.players[i].slots[j];
            if (target->card.id && target->active && !(target->flags & 6)
                && Ov002_GetSlotType(i, j) == 2 && func_ov002_021b34f4(i, j, player, slot))
                Ov002_QueueAddSlotEffect(i, j, pair, 7, 0);
        }
    }
}

int func_ov002_02267f90(int player, int area, int index)
{
    const Ov002Duel *duel = &data_ov002_022cf16c;
    int sum = area + index;
    if (sum <= 10 && (u32)player == ((u32)duel->turnPlayer ^ duel->unk1d24)
        && func_ov002_021b9e00(player, sum))
        return 0x800;
    return 0;
}
