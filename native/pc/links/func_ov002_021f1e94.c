#include "game/ov002_duel_bytes.h"
#include "game/ov002_effect.h"
#include "../../../src/overlay002/ov002_core.h"

extern int Ov002_GetSlotAttack(int a, int b);
extern int Card_GetAttackOrUnknown(int id);

int Ov002_IsVirusDestructionCandidate(void *context, int player, int idx)
{
    Ov002Effect *self = context;
    int player_off;
    char *row;

    if (player != (1 - self->player))
        return 0;
    if (idx > 4)
        return 0;

    player_off = (player & 1) * 0x868;
    row = (char *)gOv002_Duel + player_off + 0x30;
    if (((Ov002CardWord *)(row + idx * 20))->id == 0)
        return 0;

    if (Ov002_CanEffectDestroySlot(self, player, idx, 0) == 0)
        return 0;

    if (Ov002_IsSlotUnaffectedByEffect(self, player, idx) != 0)
        return 0;

    switch (self->id) {
    case 0x123b:
        return Ov002_GetSlotAttack(player, idx) >= 1500;
    case 0x188c:
        if (*(unsigned short *)((char *)gOv002_Duel_SlotActive + player_off + idx * 20) != 0) {
            return Ov002_GetSlotAttack(player, idx) <= 1500;
        }
        return Card_GetAttackOrUnknown(((Ov002CardWord *)(row + idx * 20))->id) <= 1500;
    default:
        return 1;
    }
}
