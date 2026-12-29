#include "snapshot.h"

int Ov002_CanAttackMonster(int player,int slot,int other,int target,int mode);

void Ov002_SaveAttackChoices(AttackSnapshot *destination)
{
    AttackSnapshot *snapshot=destination;
    Ov002Battle *battle=&gOv002_Battle;
    int copy=attack_copy(battle->player,battle->slot);
    snapshot->attackerCopy=copy;
    snapshot->attackerCount=gOv002_Duel.records[copy].count;
    for (int i=0; i<5; ++i) {
        copy=attack_copy(battle->other,i);
        snapshot->targetCopy[i]=copy;
        snapshot->targetCount[i]=gOv002_Duel.records[copy].count;
        snapshot->canAttack[i]=Ov002_CanAttackMonster(battle->player,battle->slot,battle->other,i,0);
    }
}
