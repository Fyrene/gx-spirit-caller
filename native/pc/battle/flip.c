#include "flip.h"
extern int Ov002_CanFlipSummon(int, int);
extern int Ov002_GetSlotCardId(int, int);
extern int Ov002_CountSpellsAndTrapsWithFilters(int, int, int, int);
extern int Card_GetFlipKind(int);

int Ov002_AiShouldFlipBeforeTribute(int player, int index) {
    if (!Ov002_CanFlipSummon(player, index))
        return 0;
    int id = Ov002_GetSlotCardId(player, index);
    Ov002Player *owner = &gOv002_Duel.players[player & 1];
    switch (id) {
    case 0x1533:
    case 0x16fa:
    case 0x19f1:
        return 1;
    case 0x11f5:
        return owner->handCount <= 5;
    case 0xffa:
    case 0x1086:
    case 0x119b:
    case 0x11c3:
    case 0x1200:
    case 0x1227:
    case 0x13ab:
    case 0x13b0:
    case 0x1413:
    case 0x152a:
    case 0x152b:
    case 0x152e:
    case 0x16ba:
    case 0x179a:
    case 0x17e0:
    case 0x186e:
    case 0x1877:
    case 0x18ba:
    case 0x18bb:
        if (!CountTargets(player, index, id, &owner->slots[index].card, 1 - player))
            return 0;
        break;
    case 0x11f0:
        if (Ov002_CountSpellsAndTrapsWithFilters(1 - player, 0, 1, 1) < 2)
            return 0;
        break;
    }
    return Card_GetFlipKind(id);
}
