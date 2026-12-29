#include "snapshot.h"

int Ov002_HaveBattleParticipantsChanged(void)
{
    Ov002Battle *battle=&gOv002_Battle;
    AttackSnapshot *snapshot=&gOv002_AttackSnapshot;
    int copy=attack_copy(battle->player,battle->slot);
    if (snapshot->attackerCopy!=copy || snapshot->attackerCount!=gOv002_Duel.records[copy].count)
        return 1;
    if (!battle->direct) {
        int target=battle->otherSlot;
        copy=attack_copy(battle->other,target);
        if (snapshot->targetCopy[target]!=copy || snapshot->targetCount[target]!=gOv002_Duel.records[copy].count)
            return 1;
    }
    return 0;
}
