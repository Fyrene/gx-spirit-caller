#include <stdlib.h>
#include "game/ov002_selection.h"

extern int Ov002_CountFreeMonsterZonesUncapped(int self);
extern int Ov002_FilterUriaLordOfSearingFlamesTrap(int a0, int a1, int a2);
extern int Ov002_FilterHamonLordOfStrikingThunderSpell(int a0, int a1, int a2);
extern int Ov002_FilterMaterialForCard6600(int player, int arg1, int arg2);

int Ov002_HasSpellTrapSummonMaterials(int player, int id) {
    int found;
    int count;
    int (*check)(int, int, int);
    int i;
    Ov002Selection *g = &gOv002_Selection;
    g->player = player;
    g->card = id;
    g->flag1 = 1;
    g->count = 0;
    found = 0;
    switch (id) {
    case 0x19a3:
        check = Ov002_FilterUriaLordOfSearingFlamesTrap;
        count = 3;
        break;
    case 0x19a4:
        check = Ov002_FilterHamonLordOfStrikingThunderSpell;
        count = 3;
        break;
    case 0x19c8:
        check = Ov002_FilterMaterialForCard6600;
        count = 2;
        break;
    default: abort(); /* caller dispatches only the three cases above */
    }
    for (i = 0; i <= 10; i++) {
        if (check(player, i, 0) != 0) {
            if (i <= 4) found = 1;
            count--;
        }
    }
    if (count > 0) return 0;
    if (found == 0) {
        if (Ov002_CountFreeMonsterZonesUncapped(player) == 0) return 0;
    }
    return 1;
}
