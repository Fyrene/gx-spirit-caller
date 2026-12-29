#include "game/ov002_duel.h"
#include "list_owner.h"

extern int Card_GetType(int x);
extern int Ov002_CanSlotGoToGrave(int a, int b);
extern int Ov002_GetSlotType(int player, int slot);
extern int Ov002_GoesToGrave(int x);

int Ov002_FilterManticoreOfDarknessCost(int a, int b, int c) {
    int r;
    if (a != pc_list_owner()->side) return 0;
    if (b <= 4) {
        if (Ov002_CanSlotGoToGrave(a, b + c) == 0) return 0;
        r = Ov002_GetSlotType(a, b + c);
        if (r == 11 || r == 12 || r == 16) return 0x800;
    } else if (b == 11) {
        Ov002CardWord *row = gOv002_Duel.players[a & 1].hand;
        if (Ov002_GoesToGrave(row[c].index * 2 + row[c].player) == 0) return 0;
        r = Card_GetType(row[c].id);
        switch (r) {
        case 11:
        case 12:
        case 16:
            return 0x800;
        }
    }
    return 0;
}
