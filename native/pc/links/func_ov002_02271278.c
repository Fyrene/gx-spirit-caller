#include "game/ov002_selection.h"

extern unsigned int Card_GetType(int id);
extern unsigned int Card_GetAttribute(int id);
extern int Ov002_GetSlotType(int player, int slot);
extern int Ov002_SlotHasAttribute(int a, int b, int bit);
int Ov002_FilterSummonRemovalMonster(int player, int a, int b) {
    unsigned int card;
    int sum;
    int result;
    if (player != gOv002_Selection.player)
        return 0;
    sum = a + b;
    if (sum > 4)
        return 0;
    card = gOv002_Selection.card;
    switch (card) {
    case 0x1466:
    case 0x18b4:
    case 0x19ca:
        result = Ov002_GetSlotType(player, sum);
        result = (unsigned)result == Card_GetType(card);
        break;
    case 0x16c9:
    case 0x16cb:
    case 0x16e4:
        result = Ov002_SlotHasAttribute(player, sum, gOv002_Selection.part1 ? 2 : 1);
        break;
    default:
        result = Ov002_SlotHasAttribute(player, sum, Card_GetAttribute(card));
        break;
    }
    return result ? 0x800 : 0;
}
