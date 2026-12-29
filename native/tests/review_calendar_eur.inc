typedef struct { unsigned short pad, timer; int other; } TimerEntry;
typedef struct { char pad[0xa80]; TimerEntry entries[16]; } Timers;
void SysWork_StartNewDay(void) {
    int i;
    char *sw = (char *)GetSystemWork();
    unsigned char *p;
    for (i = 0; i < 2 - (*(unsigned short *)(data_0210674c + 0x5c) & 3); i++) {
        PackShop_SellSome();
    }
    *(unsigned short *)(data_0210674c + 0x5c) = 0;
    for (i = 0; i < 0x5f; i++, sw += 0x18) {
        *(unsigned int *)(sw + 0x10) &= ~0xff0;
    }
    switch (SysWork_GetWeekday()) {
    case 1: PackShop_PlanDelivery(); break;
    case 2: PackShop_TakeDelivery(); break;
    case 5:
        if (SysWork_IsSecondShipDue(SysWork_GetWeekdayAfter(1))) {
            *(unsigned int *)MapPlace_GetBits() |= 0x4000;
        }
        break;
    case 6:
        if (SysWork_CheckSecondShip()) {
            *(unsigned int *)MapPlace_GetBits() &= ~0x4000;
        }
        if (SysWork_IsFirstShipDue(SysWork_GetWeekdayAfter(1))) {
            *(unsigned int *)MapPlace_GetBits() |= 0x2000;
        }
        break;
    case 0:
        if (SysWork_CheckFirstShip()) {
            SysWork_ResetShipPoints();
            *(unsigned int *)MapPlace_GetBits() &= ~0x2000;
        }
        break;
    }
    for (i = 0; i < 0x10; i++) {
        if (((Timers *)gSave)->entries[i].timer != 0)
            --((Timers *)gSave)->entries[i].timer;
    }
    Mail_ClearDayMarks();
    SysWork_AddDays(1);
    p = gSave;
    for (i = 0; i < 0x1a; i++, p += 0x1c) {
        Pack_UpdateState(i + 1);
        switch (i) {
        case 5: case 13: case 15: case 16:
            p[0x156d] = 0x32;
            break;
        }
    }
}
