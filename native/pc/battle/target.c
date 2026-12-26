#include "../request/request.h"
#include "target.h"

int Ov002_FilterAttackTarget(int player, int area, int index);
int Ov002_FilterAttackTribute(int player, int area, int index);

TargetFilter pc_battle_target_filter(int kind, int reference)
{
    if ((kind == 7 || kind == 9) && reference == PC_ATTACK_TARGET)
        return Ov002_FilterAttackTarget;
    if (kind == 7 && reference == PC_ATTACK_TRIBUTE)
        return Ov002_FilterAttackTribute;
    TargetFilter request = pc_request_filter(kind, reference);
    if (request) return request;
    return pc_target_filter(kind, reference);
}
