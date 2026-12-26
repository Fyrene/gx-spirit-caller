#include "snapshot.h"

int Ov002_HaveBattleParticipantsChanged(void)
{
    Ov002Battle *battle=&gOv002_Battle;
    AttackSnapshot *snapshot=&gOv002_AttackSnapshot;
    unsigned copy=attack_copy(battle->player,battle->slot);
    if (snapshot->attacker!=copy || snapshot->count!=data_ov002_022cf16c.records[copy].count)
        return 1;
    if (!battle->direct) {
        int target=battle->otherSlot;
        copy=attack_copy(battle->other,target);
        if (snapshot->copies[target]!=copy || snapshot->counts[target]!=data_ov002_022cf16c.records[copy].count)
            return 1;
    }
    return 0;
}
