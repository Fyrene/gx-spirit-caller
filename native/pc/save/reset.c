#include "game_save.h"
#include "mail.h"
#include "game/scene2d.h"

extern void SysWork_Init(void);
extern void Mail_SendSpecial(int entry);

/* Save_ResetData and Save_ResetFlags. All the DS global labels involved
 * point into the same player image. Reset the ring and suffix too. */
int Save_ResetData(void) {
    static const unsigned char blank[PC_SAVE_BYTES];
    pc_restore_snapshot(blank);
    SysWork_Init();
    gSave.level = 1;
    gSave.wifiLevel = 1;
    gSave.points = 500;
    gSave.language = Save_GetConsoleLanguage();
    Save_SetOwnerName();
    gSave.shopDay = -1;
    if (!Save_SetStarterDeck())
        return 0;
    Mail_ResetOpen();
    Mail_SendSpecial(2);
    Mail_SendSpecial(1);
    Mail_SendSpecial(0);
    gSave.looks = 0x21 | 0x8400 | 0x52000000;
    return 1;
}
