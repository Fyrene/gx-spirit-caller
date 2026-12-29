#include "chapter_state.h"
#include "game/system_work.h"
extern int SysWork_GetTimeSlot(void);
extern int SysWork_IsWeekday(void);
extern int SysWork_IsMondayToThursday(void);
extern void SysWork_SetSecondShipEnabled(unsigned int value);
extern void SysWork_OpenPlace(int id);
extern void Academy_ClosePlace(int unused0);
extern void SysWork_SetBackgroundVariant(unsigned int value);
extern char *MapPlace_GetBits(void);
extern void SysWork_MarkStoryDay(void);
extern unsigned int StoryEvent_GetTrigger(void *obj);
struct Bits { unsigned int b0:1; unsigned int b1:1; };
void Story_HandleChapter23(int *o) {
    char *sw = (char *)GetSystemWork();
    int *flags;
    int x;
    if (((struct Bits *)(sw + 0x8d8))->b0 == 0) return;
    switch (*(int *)(sw + 0x920)) {
    case 0: break;
    case 1:
        if (SysWork_IsMondayToThursday() == 0) return;
        if (SysWork_GetTimeSlot() != 5) return;
        if ((int)Save_GetSchoolLevel() >= 15) o[2] = 0x00170100;
        break;
    case 2:
        o[2] = 0x00170200;
        SysWork_MarkStoryDay();
        break;
    case 3:
        if ((unsigned int)SysWork_GetDay() < (unsigned int)(*(int *)(sw + 0x8dc) + 1)) return;
        if (SysWork_IsWeekday() == 0) return;
        if (SysWork_GetTimeSlot() != 5) return;
        o[2] = 0x00170300;
        SysWork_OpenPlace(0x7b);
        flags = (int *)MapPlace_GetBits();
        *flags |= 0x2000;
        break;
    case 4:
        o[2] = 0x00170400;
        *(int *)(sw + 0x900) |= 0x1000000;
        break;
    case 5:
        switch (*(int *)(sw + 0x924)) {
        case 0: break;
        case 1:
            *(int *)(sw + 0x924) = 4; /* fallthrough */
        case 4:
            if (StoryEvent_GetTrigger(o) != 3) return;
            if (SysWork_GetPlace() != 0x7b) return;
            o[2] = 0x00170500;
            x = *(int *)(sw + 0x8e0);
            x = (x & ~1) | 1;
            *(int *)(sw + 0x8e0) = x;
            flags = (int *)MapPlace_GetBits();
            *flags &= ~0x2000;
            break;
        case 3:
            if (((struct Bits *)(sw + 0x8e0))->b0 != 0) return;
            if (SysWork_GetDuelResult() == 0) {
                o[2] = 0x00170504;
                if (((struct Bits *)(sw + 0x8e0))->b1 == 0) {
                    *(int *)(sw + 0x924) -= 1;
                }
                *(int *)(sw + 0x900) &= ~0x1000000;
                Academy_ClosePlace(0x7b);
            } else {
                o[2] = 0x00170502;
            }
            break;
        case 2:
            o[2] = 0x00170503;
            if (((struct Bits *)(sw + 0x8e0))->b1 == 0) {
                *(int *)(sw + 0x920) = 5;
                *(int *)(sw + 0x924) = 5;
            }
            break;
        }
        break;
    case 6:
        o[2] = 0x00170600;
        SysWork_MarkStoryDay();
        SysWork_SetBackgroundVariant(1);
        SysWork_SetSecondShipEnabled(1);
        break;
    }
}
