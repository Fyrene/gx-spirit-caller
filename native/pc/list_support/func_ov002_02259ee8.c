#include "summon.h"
extern int Ov002_SlotHasCurrentTurnEffectValue(int a, int b, int c, int d);
extern int Ov002_TriggerDestinyHeroDiamondDudeEffect(int a, int b, int c);

void Ov002_RunAreaAction(int arg0, int arg1, int arg2, int arg3) {
    unsigned i;

    if (arg1 == 0xe && Ov002_SlotHasCurrentTurnEffectValue(arg0, 0xb, 0x1a04, arg3) != 0) {
        Ov002_TriggerDestinyHeroDiamondDudeEffect(arg0, arg2, arg3);
        return;
    }
    for (i = 0; i < 0x1b; i++) {
        if (arg2 == gOv002_AreaActions[i].id) {
            if (gOv002_AreaActions[i].action(arg0, arg2, arg3) != 0)
                return;
        }
    }
}
