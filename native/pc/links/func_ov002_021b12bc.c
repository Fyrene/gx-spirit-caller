#include "game/ov002_duel.h"
extern int Card_IsMonster(int x);
extern void Ov002_OpenCardList(int a, int b, int c, int d);
extern void func_ov002_02258168(int a);
extern void func_ov002_022582b4(int arg);
extern void func_ov002_02258384(void);
extern void func_ov002_022583b4(int a, int b, void *c);
extern void func_ov002_022584ac(int a);
extern void func_ov002_02258500(int a, int b, int c);
extern void func_ov002_022585dc(void);
extern int func_ov002_02271a78(int arg0, int arg1, int arg2);

void func_ov002_021b12bc(void) {
    int state = data_ov002_022cf16c.selectedAction;
    switch (state) {
    case 8:
    case 9:
        func_ov002_022584ac((unsigned short)state);
        return;
    case 5:
        func_ov002_02258384();
        return;
    case 6:
        func_ov002_02271a78(0, 0, 1);
        return;
    case 7:
        func_ov002_022583b4(0, 0, 0);
        return;
    case 4:
        func_ov002_02271a78(1, 0, 1);
        return;
    case 2:
        func_ov002_02271a78(1, 1, 0);
        return;
    case 3: {
        int kind = data_ov002_022cf16c.selectedArea;
        switch (kind) {
        case 11:
            if (Card_IsMonster(data_ov002_022cf16c.selectedId)) {
                func_ov002_022582b4(0);
                return;
            }
            func_ov002_022583b4(1, 0, 0);
            return;
        case 12:
        case 13:
        case 14:
        case 15:
            func_ov002_02258500(0, data_ov002_022cf16c.selectedPlayer, kind);
            return;
        default:
            func_ov002_02258168(0);
            return;
        }
    }
    case 10:
        func_ov002_022585dc();
        return;
    case 1:
        Ov002_OpenCardList(data_ov002_022cf16c.selectedPlayer, data_ov002_022cf16c.selectedArea - 11,
                           -1, data_ov002_022cf16c.selectedArea);
        data_ov002_022cf16c.selectionDone = 0;
        return;
    default:
        data_ov002_022cf16c.selectionDone = 0;
        return;
    }
}
