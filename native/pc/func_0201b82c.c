#include "chapter_state.h"
typedef unsigned long long u64;
struct Low8 { unsigned int b:8; };
struct Rng { u64 state, mult, add; };
extern struct Rng gRandom;
#include "game/system_work.h"
extern int SysWork_GetDuelistThunk(void *p);
extern unsigned int StoryEvent_GetTrigger(void *obj);
extern int Duelist_GetPerson(int);
extern unsigned int Duelist_GetArea(int);
extern int SysWork_GetPointDistance(void);
extern int Story_GetChapter(void);
extern int Story_GetPart(void);
extern int Ov000_HasDuelScript(int, int, int, int);
extern int Duelist_IsSpirit(int);
extern int Spirit_GetObtainChance(int);
extern unsigned int Duelist_GetMissingItems(int);
extern int Duelist_GetClosetItemChance(int);
extern int Duelist_IsPlaceVisible(int);
extern int Duelist_CanRollPlaceReveal(int arg0);
extern int Duelist_GetPlaceRevealChance(int);
extern int Duelist_GetBaseRecipeChance(int);
extern int Duelist_HasReceivedRecipe(int);
extern int Duelist_GetRecipeRewardChance(int);
extern int Duelist_GetCardGiftChance(int arg0);
#define RANDOM() (gRandom.state = gRandom.mult * gRandom.state + gRandom.add, (unsigned int)(((u64)(unsigned int)(gRandom.state >> 32) * 101) >> 32))
int StoryEvent_CheckDuelist(unsigned int *obj) {
    int id = SysWork_GetDuelistThunk(GetSystemWork());
    unsigned int mode = StoryEvent_GetTrigger(obj);
    unsigned int roll;
    int a;
    Duelist_GetPerson(id);
    switch (mode) {
    case 2:
        Duelist_GetArea(0);
        SysWork_GetPointDistance();
        break;
    case 6:
        if (id == 0x2f) { obj[4] |= 0x10; break; }
        a = Story_GetChapter();
        if (Ov000_HasDuelScript(a, Story_GetPart(), id, 1)) {
            if (gDuelistParams[id].kind == 2) obj[4] |= 0x200;
            else obj[4] |= 0x100;
        } else obj[4] |= 0x80;
        break;
    case 7:
        id = ((struct Low8 *)&obj[5])->b;
        if (SysWork_GetDuelResult()) break;
        if (Duelist_IsSpirit(id)) {
            roll = RANDOM();
            if (roll < (unsigned)Spirit_GetObtainChance(id)) obj[4] |= 0x20;
        } else if (Duelist_GetMissingItems(id)) {
            roll = RANDOM();
            if (roll < (unsigned)Duelist_GetClosetItemChance(id)) obj[4] |= 2;
        } else if (!Duelist_IsPlaceVisible(id) && Duelist_CanRollPlaceReveal(id)) {
            roll = RANDOM();
            if (roll < (unsigned)Duelist_GetPlaceRevealChance(id)) obj[4] |= 4;
        } else if (Duelist_IsPlaceVisible(id)) {
            if (Duelist_GetBaseRecipeChance(id) && !Duelist_HasReceivedRecipe(id)) {
                roll = RANDOM();
                if (roll < (unsigned)Duelist_GetRecipeRewardChance(id)) obj[4] |= 8;
            } else {
                roll = RANDOM();
                if (roll < (unsigned)Duelist_GetCardGiftChance(id)) obj[4] |= 0x10;
            }
        }
        break;
    case 8: break;
    }
    return 0;
}
