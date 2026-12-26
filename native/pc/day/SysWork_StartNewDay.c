#include "day.h"
extern void Mail_ClearDayMarks(void);
extern void SysWork_AddDays(unsigned);
extern int SysWork_GetWeekdayAfter(int);
extern int SysWork_GetWeekday(void);
extern void func_0201a388(void);
extern int func_0201a3b8(int);
extern int func_0201a3ec(void);
extern int func_0201a454(int);
extern int func_0201a498(void);
extern char *MapPlace_GetBits(void);

void SysWork_StartNewDay(void) {
    int i;
    char *sw = GetSystemWork();
    for (i = 0; i < 2 - (gSave.shopFlags & 3); i++) {
        PackShop_SellSome();
    }
    gSave.shopFlags = 0;
    for (i = 0; i < 0x5f; i++, sw += 0x18) {
        *(unsigned int *)(sw + 0x10) &= ~0xff0;
    }
    switch (SysWork_GetWeekday()) {
    case 1: PackShop_PlanDelivery(); break;
    case 2: PackShop_TakeDelivery(); break;
    case 5:
        if (func_0201a454(SysWork_GetWeekdayAfter(1))) {
            *(unsigned int *)MapPlace_GetBits() |= 0x4000;
        }
        break;
    case 6:
        if (func_0201a498()) {
            *(unsigned int *)MapPlace_GetBits() &= ~0x4000;
        }
        if (func_0201a3b8(SysWork_GetWeekdayAfter(1))) {
            *(unsigned int *)MapPlace_GetBits() |= 0x2000;
        }
        break;
    case 0:
        if (func_0201a3ec()) {
            func_0201a388();
            *(unsigned int *)MapPlace_GetBits() &= ~0x2000;
        }
        break;
    }
    for (i = 0; i < 0x10; i++) {
        if (gSave.spiritStates[i].rest != 0)
            --gSave.spiritStates[i].rest;
    }
    Mail_ClearDayMarks();
    SysWork_AddDays(1);
    for (i = 0; i < 0x1a; i++) {
        Pack_UpdateState(i + 1);
        switch (i) {
        case 5: case 13: case 15: case 16:
            gSave.packs[i].stock = 0x32;
            break;
        }
    }
}
