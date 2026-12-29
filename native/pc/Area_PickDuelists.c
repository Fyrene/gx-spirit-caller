#include "map_schedule.h"
#include <stdlib.h>
typedef struct { u32 id:16; u32 rest:16; } Slot;
typedef MapRandom Random;

#include "game/system_work.h"
/* The forwarding thunk returns the integer produced by Time_GetSlot. */
extern int SysWork_GetTimeSlot(void);
extern void Time_ComputeCurrentSlotBit(void);
extern int Story_GetPhase(int x);
extern int Story_GetChapter(void);
extern int Story_GetPart(void);
extern int SysWork_GetWeekday(void);
extern int Weekday_IsMondayToFriday(int x);
extern int Duelist_IsSpirit(int id);
extern unsigned int Area_GetSpecialDuelistChance(void);
extern unsigned int Area_GetRareDuelistChance(void);
/* This forwarding helper receives an id in r0 in the original. */
extern int Spirit_IsObtained(int id);
extern int SysWork_CheckFirstShip(void);
extern int SysWork_CheckSecondShip(void);
extern int Area_GetDuelistCountLimit(int x);
static inline const Schedule *schedule(int level, int id, int mode) {
    return &gDuelistSchedules[Story_GetPhase(level) - 1][id][!Weekday_IsMondayToFriday(mode)];
}
static inline u32 MATH_Rand32(Random *context, u32 max) {
    context->state = context->multiplier * context->state + context->increment;
    if (max == 0) {
        return (u32)(context->state >> 32);
    } else {
        return (u32)(((context->state >> 32) * max) >> 32);
    }
}
void Area_PickDuelists(int category, int unused, Slot *out, int *count) {
    (void)unused;
    Slot candidates[16];
    int n, i, level, mode, id;
    int special, allow3, allow4, score;
    Slot *next;
    int offset, rare;
    u32 r, threshold;
    int amount, j, chosen;
    int min_amount;
    GetSystemWork();
    Time_ComputeCurrentSlotBit();
    Story_GetPhase(Story_GetChapter());
    level = Story_GetChapter();
    offset = SysWork_GetTimeSlot();
    r = MATH_Rand32(&gRandom, 4);
    threshold = MATH_Rand32(&gRandom, 101);
    special = r * (Area_GetSpecialDuelistChance() > threshold);
    rare = special != 0;
    if (rare) {
        threshold = MATH_Rand32(&gRandom, 101);
        rare = Area_GetRareDuelistChance() > threshold;
    }
    if (!rare) rare = 0;
    else rare = special - 1;
    n = 0;
    mode = SysWork_GetWeekday();
    allow3 = SysWork_CheckFirstShip();
    allow4 = SysWork_CheckSecondShip();
    next = candidates;
    *count = 0;
    for (i = 0; i < 95; i++) {
        id = i + 1;
        score = Story_GetPart();
        score += Story_GetChapter() * 100;
        if (gDuelistParams[id].kind == -1) continue;
        if (score < schedule(level, i + 1, mode)->start) continue;
        if (score > schedule(level, i + 1, mode)->end) continue;
        if (category != schedule(level, i + 1, mode)->categories[offset]) continue;
        if (id == 47) {
            if (rare) { } else continue;
        } else if (Duelist_IsSpirit(id)) {
            if (special == 0) continue;
            if (!Spirit_IsObtained(id)) { } else continue;
        } else {
            switch (gDuelistParams[id].kind) {
            case 3: if (allow3) break; continue;
            case 4: if (allow4 == 0) continue; break;
            }
        }
        if (n >= 16)
            abort();
        n++;
        next->id = id;
        next++;
    }
    Area_GetDuelistCountLimit(category);
    min_amount = 1;
    amount = min_amount + MATH_Rand32(&gRandom, Area_GetDuelistCountLimit(category) - min_amount + 1);
    if (n == 0) *count = 0;
    if (category > 16) amount = 1;
    if (n <= amount) {
        for (j = 0; j < n; j++) {
            out[*count].id = candidates[j].id;
            (*count)++;
        }
    } else {
        for (j = 0; j < amount; j++) {
            chosen = MATH_Rand32(&gRandom, n);
            out[*count].id = candidates[chosen].id;
            (*count)++;
            for (; chosen < n - 1; chosen++) candidates[chosen] = candidates[chosen+1];
            n--;
        }
    }
}
