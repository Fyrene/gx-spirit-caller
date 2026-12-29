/* 02253d2c and 02267f90 use the same slot and turn state as standby. */
#include "duel.h"
extern int Ov002_GetSlotLinkKind(int, int, int, int);
extern int Ov002_GetSlotCounterBelowLimit(int, int);
extern int Ov002_GetSlotType(int, int);
extern void Ov002_QueueAddSlotEffect(int, int, u16, int, u16);
extern void Ov002_QueueIncrementOrResetSlotCounter(int, int, int);
extern void Ov002_QueueCardActivation(int, int, int);
extern int Ov002_GetSlotSpellCounterCount(int, int);

void Ov002_UpdateCastleOfDarkIllusions(int player, int slot, int skip)
{
    const Ov002Slot *source = &gOv002_Duel.players[player & 1].slots[slot];
    if (!(source->flags & (1u << 5))) return;
    if (Ov002_GetSlotCounterBelowLimit(player, slot) >= 4) return;
    Ov002_QueueIncrementOrResetSlotCounter(player, slot, 1);
    if (skip || (source->flags & (1u << 6))) return;
    Ov002_QueueCardActivation(player, slot, source->card.index * 2 + source->card.player);
    u16 pair = (u8)player | ((u8)slot << 8);
    for (int i = 0; i < 2; ++i) {
        for (int j = 0; j < 5; ++j) {
            const Ov002Slot *target = &gOv002_Duel.players[i].slots[j];
            if (target->card.id && target->active && !(target->flags & 6)
                && Ov002_GetSlotType(i, j) == 2 && Ov002_GetSlotLinkKind(i, j, player, slot))
                Ov002_QueueAddSlotEffect(i, j, pair, 7, 0);
        }
    }
}

int Ov002_FilterStandbySpellCounter(int player, int area, int index)
{
    const Ov002Duel *duel = &gOv002_Duel;
    int sum = area + index;
    if (sum <= 10 && (u32)player == ((u32)duel->turnPlayer ^ duel->unk1d24)
        && Ov002_GetSlotSpellCounterCount(player, sum))
        return 0x800;
    return 0;
}
