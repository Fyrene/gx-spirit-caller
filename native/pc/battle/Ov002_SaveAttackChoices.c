#include "snapshot.h"

int Ov002_CanAttackMonster(int player,int slot,int other,int target,int mode);

void Ov002_SaveAttackChoices(void *destination)
{
    AttackSnapshot *snapshot=destination;
    Ov002Battle *battle=&gOv002_Battle;
    unsigned copy=attack_copy(battle->player,battle->slot);
    snapshot->attacker=copy;
    snapshot->count=data_ov002_022cf16c.records[copy].count;
    for (int i=0; i<5; ++i) {
        copy=attack_copy(battle->other,i);
        snapshot->copies[i]=copy;
        snapshot->counts[i]=data_ov002_022cf16c.records[copy].count;
        snapshot->allowed[i]=Ov002_CanAttackMonster(battle->player,battle->slot,battle->other,i,0);
    }
}
