struct Obj { unsigned short _0; unsigned short side:1; unsigned short _p:5; unsigned short type:6; unsigned short _q:4; char _4[16]; int f14; };
struct G { int f0; int f4; int f8; char _c[20]; int f20; };
extern struct G gOv002_Battle;
extern unsigned short gOv002_Duel_BattlePosition[];
extern unsigned short gOv002_Duel_SlotActive[];

int Ov002_CanActivateOnAttackOfFaceUpDefender(struct Obj *obj, int unused1) {
    (void)unused1;
    int side;
    unsigned int idx;
    if (obj->type != 0x12) {
        return 0;
    }
    if (obj->f14 == 0) {
        return 0;
    }
    side = obj->side;
    if (gOv002_Battle.f0 != 1 - side) {
        return 0;
    }
    if (gOv002_Battle.f4 != side) {
        return 0;
    }
    if (gOv002_Battle.f8 != 0) {
        return 0;
    }
    idx = (gOv002_Battle.f4 & 1) * 0x868;
    if (*(unsigned short *)((char *)gOv002_Duel_SlotActive + idx + gOv002_Battle.f20 * 20) == 0) {
        return 0;
    }
    return *(unsigned short *)((char *)gOv002_Duel_BattlePosition + idx + gOv002_Battle.f20 * 20) != 0;
}

#include "checks.h"

int check_Ov002_CanActivateOnAttackOfFaceUpDefender(void *card, void *context)
{
    return Ov002_CanActivateOnAttackOfFaceUpDefender(card, context != 0);
}
