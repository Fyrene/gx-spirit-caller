#include "game/ov002_duel.h"

#include "list_owner.h"

extern int Card_GetAttackOrUnknown(int x);
extern int Card_IsMonster(int x);
extern int Ov002_CountFittingSlotsOf(void *card, int side);

int Ov002_FilterHandMonsterByTargetAttack(int player, int kind, int idx) {
    PcTrigger *owner = pc_list_owner();
    if (player != owner->side) {
        return 0;
    }
    if (kind == 11) {
        u32 id = gOv002_Duel.players[player & 1].hand[idx].id;
        owner->target_slots[2] = Card_GetAttackOrUnknown(id);
        if (Card_IsMonster(id) != 0) {
            if (owner->target_slots[2] != 0xffff) {
                if (Ov002_CountFittingSlotsOf(owner, 1 - player) != 0) {
                    return 0x800;
                }
            }
        }
    }
    return 0;
}
