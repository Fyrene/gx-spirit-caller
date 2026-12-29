#include "chapter_state.h"
#include "game/system_work.h"
extern int SysWork_GetPartOfDay(void);
extern int SysWork_GetTimeSlot(void);
extern int SysWork_IsWeekday(void);
extern int SysWork_IsMondayToThursday(void);
extern int SysWork_GetDuelist(void);
extern unsigned int StoryEvent_GetTrigger(void *obj);
struct Bit02013c64 { unsigned int b0 : 1; };
void Story_HandleChapter3(int *dst) {
    char *sw = (char *)GetSystemWork();
    if (((struct Bit02013c64 *)(sw + 0x8d8))->b0 == 0) return;
    switch (*(int *)(sw + 0x920)) {
    case 0: break;
    case 1:
        switch (*(int *)(sw + 0x924)) {
        case 1:
            *(int *)(sw + 0x924) = 3; /* fallthrough */
        case 3:
            if (SysWork_IsWeekday() != 0) {
                if (StoryEvent_GetTrigger(dst) == 4) {
                    if (SysWork_GetTimeSlot() == 0) dst[2] = 0x30100;
                }
            }
            break;
        case 2:
            if (StoryEvent_GetTrigger(dst) == 5) dst[2] = 0x30101;
            break;
        }
        break;
    case 2:
        if (SysWork_GetPlace() == 0x6a) {
            if (SysWork_GetDuelist() == 4) dst[2] = 0x30200;
        }
        break;
    case 3:
        switch (*(int *)(sw + 0x924)) {
        case 1:
            *(int *)(sw + 0x924) = 3; /* fallthrough */
        case 3:
            if ((int)Save_GetSchoolLevel() >= 4) {
                if (SysWork_GetPartOfDay() == 2) {
                    if (StoryEvent_GetTrigger(dst) == 8) {
                        dst[2] = 0x30300;
                        ((struct Bit02013c64 *)(sw + 0x8e0))->b0 = 1;
                    }
                }
            }
            break;
        case 2:
            if (((struct Bit02013c64 *)(sw + 0x8e0))->b0 == 0) {
                if (SysWork_GetDuelResult() == 0) dst[2] = 0x30301;
                else dst[2] = 0x30302;
            }
            break;
        }
        break;
    case 4:
        if (StoryEvent_GetTrigger(dst) == 4) {
            if (SysWork_GetTimeSlot() == 0) {
                if (SysWork_IsMondayToThursday() != 0) dst[2] = 0x30400;
            }
        }
        break;
    case 5:
        if (StoryEvent_GetTrigger(dst) == 5) dst[2] = 0x30500;
        break;
    case 6:
        dst[2] = 0x30600;
        break;
    }
}
