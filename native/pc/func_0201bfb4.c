#include "game/ov011_core.h"
#include "story_code.h"
#include "map_schedule.h"

extern int SysWork_GetDuelistThunk(void *);
extern void SysWork_Clear8E4HighByte(void);
extern int Duelist_IsFirstMeeting(int);
extern void Duelist_SetMet(int, int);
extern int Story_GetChapter(void), Story_GetPart(void);
extern void Duelist_GiveCard(ScriptWork *, int);

static unsigned roll(void) {
    gRandom.state = gRandom.multiplier * gRandom.state + gRandom.increment;
    return (unsigned)(((gRandom.state >> 32) * 101) >> 32);
}

void StoryEvent_HandleMeeting(void) {
    SystemWork *sys = SYSTEM_WORK();
    ScriptWork *event = SCRIPT_WORK();
    int id = SysWork_GetDuelistThunk(sys);
    int active = 0;
    if (event->flags & 0x10) {
        Duelist_GiveCard(event, id);
        Duelist_SetMet(id, 1);
        SysWork_Clear8E4HighByte();
    } else {
        int kind = SCRIPT_NOBTL;
        if (!(event->flags & 0x80)) {
            kind = SCRIPT_BEBTL;
            active = 1;
        }
        if (Duelist_IsFirstMeeting(id) && !(event->flags & SCRIPT_FLAG_200) && !Duelist_IsSpirit(id)) {
            int a = Story_GetChapter();
            int b = Story_GetPart();
            if (Ov000_HasScript(a, b, id, SCRIPT_FASTINP))
                kind = SCRIPT_FASTINP;
        }
        Duelist_SetMet(id, 1);
        pc_queue_story_code(Story_LoadDuelistScript(id, kind));
    }
    if (active) {
        int chance = Spirit_GetEffect(4);
        sys->storyStep = 2;
        if (event->flags & SCRIPT_FLAG_200) {
            sys->spiritDuel = 0;
            event->nextScene = 1;
        } else if (chance && roll() < (unsigned)chance) {
            sys->spiritDuel = 1;
            sys->storyStep = 1;
            Duelist_GetState(id)->talkedHere = 0;
        } else {
            sys->spiritDuel = 0;
            event->nextScene = 1;
        }
        event->duelist = id;
        event->duelKind = 0;
    } else {
        event->flags = 0;
        event->nextScene = 0;
        sys->storyStep = 0;
        event->duelist = 0;
        SysWork_SetDuelist(0);
    }
}
