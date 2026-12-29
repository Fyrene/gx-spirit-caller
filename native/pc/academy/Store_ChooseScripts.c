#include "game/ov000_core.h"
#include <stdlib.h>
extern int SysWork_GetWeekday(void);
extern int Store_GetClerk(void);
extern int Store_TakeNewPackMarks(void);
extern int SysWork_CheckFirstShip(void);
extern int Story_GetChapter(void);
extern int SysWork_CheckSecondShip(void);
extern int Store_GetCollectedPacks(void);
extern int Store_GetPresentCount(void);
extern int Duelist_PickCard(int);
extern void Card_GiveWithData(int card, int count);
int Store_ChooseScripts(int mode) {
    SystemWork *work = SYSTEM_WORK();
    int result = 0;
    int item;
    int state;
    u32 bits;
    ScriptWork *entry;
    switch (mode) {
    case 0:
        state = Store_GetClerk();
        if (state != 0) {
            if (state == 2 && work->metSeiko == 0) {
                work->metSeiko = 1;
                result |= 2;
            }
            if (SysWork_GetWeekday() == 3) result |= 4;
            if (Store_TakeNewPackMarks() != 0) result |= 8;
            if (SysWork_CheckFirstShip() != 0 && Story_GetChapter() >= 11) {
                result |= 16;
            } else if (SysWork_CheckSecondShip() != 0) result |= 32;
            if (result == 0) result |= 64;
        } else result |= 1;
        break;
    case 1:
        bits = Store_GetCollectedPacks();
        bits &= ~(u32)gSave.collectedPacks;
        if (bits != 0) {
            work->preLists = bits;
            gSave.collectedPacks |= bits;
            result |= 128;
        }
        if (Store_GetPresentCount() != 0) {
            switch (Store_GetClerk()) {
            case 2: case 3:
                item = 31;
                gSave.spentElsewhere -= 5000;
                break;
            case 1:
                item = 30;
                gSave.spentAtTome -= 5000;
                break;
            default: abort(); /* Present count must be zero without a clerk. */
            }
            entry = SysWork_GetStoryEvent();
            entry->yourCard = Duelist_PickCard(item);
            Card_GiveWithData(SysWork_GetStoryEvent()->yourCard, 1);
            result |= 256;
        }
        result |= 512;
        break;
    }
    return result;
}
