#include "game/ov002_duel.h"
extern int Ov002_IsUnaffectedByTrap(int, int, int);

/* EUR 0226c884. requestValues[1] contains a packed side/zone pair. */
int func_ov002_0226c884(int player, int slot, int index) {
    Ov002Duel *duel = &data_ov002_022cf16c;
    if (player != duel->requestPlayer)
        return 0;
    slot += index;
    if (slot > 10 || !duel->players[player & 1].slots[slot].card.id)
        return 0;
    u16 value = duel->requestValues[1];
    u16 packed = (u8)player | ((u8)slot << 8);
    if (value == packed)
        return 0;
    return Ov002_IsUnaffectedByTrap(player, slot, player != (value & 255)) ? 0 : 0x800;
}
