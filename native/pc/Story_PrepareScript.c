#include "game/ov011_core.h"
#include "story_code.h"

extern void func_02013a64(void), func_0201bfb4(void);
extern int func_02018a2c(void *), func_020196d8(void);
extern unsigned SysWork_GetDuelResult(void);
extern int SysWork_GetPlace(void), Duelist_IsValid(int);
extern void PlayerTitle_CheckSpirits(int), PlayerTitle_CheckDuelists(int);
extern void PlayerTitle_CheckRecipes(void), Mail_CheckThirtyDuels(int);
extern void StoryEvent_Prepare(char *);
extern void StoryEvent_HandleDuelEnd(ScriptWork *);
extern char data_020c5d90[];

/* EUR Story_PrepareScript returns the event record. Its loaded code
 * transfers to Ov000_StartScript separately, without widening the save. */
char *Story_PrepareScript(void) {
    SystemWork *sys = SYSTEM_WORK();
    ScriptWork *event = SCRIPT_WORK();
    int saved;
    sys->showWindow = 0;
    sys->hideWindow = 0;
    switch (sys->storyStep) {
    case 3:
        if (event->flags & 0x10000)
            Story_LoadGoToScript(0x10000, 1);
        event->nextScene = 0;
        sys->storyStep = 0;
        event->flags = 0;
        break;
    case 4:
        if (event->flags & 0x8000) {
            Story_LoadGoToScript(0x8000, 1);
            sys->storyStep = 0;
            event->flags = 0;
        } else if (event->flags & 0x20000) {
            Story_LoadGoToScript(0x20000, 1);
            sys->storyStep = 3;
            event->flags = 0x10000;
        }
        event->nextScene = 0;
        break;
    case 1:
        if (sys->spiritDuel == 1) {
            sys->storyStep = 2;
            event->nextScene = 1;
        } else {
            event->nextScene = 0;
            sys->storyStep = 0;
            SysWork_SetDuelist(0);
        }
        event->scriptRef = 0;
        break;
    case 2:
        saved = SysWork_GetDuelResult();
        PlayerTitle_CheckSpirits(event->duelist);
        PlayerTitle_CheckDuelists(event->duelist);
        PlayerTitle_CheckRecipes();
        Mail_CheckThirtyDuels(event->duelist);
        StoryEvent_HandleDuelEnd(event);
        event->nextScene = 0;
        sys->storyStep = 0;
        event->flags = 0;
        if (Duelist_IsSpirit(event->duelist))
            sys->hideWindow = 1;
        else
            sys->showWindow = 1;
        SysWork_SetDuelist(0);
        if (saved == 1 && func_020196d8())
            SysWork_SetNextScene(7);
        break;
    default:
        func_02013a64();
        if (!event->flags && !event->chapterScript)
            StoryEvent_Prepare((char *)event);
        event->chapterLoaded = 0;
        if (event->chapterScript) {
            Story_StartChapterScript();
            event->flags = 0;
            event->chapterScript = 0;
            event->chapterLoaded = 1;
            SysWork_SetDuelist(0);
        } else {
            saved = func_02018a2c(sys);
            if (Duelist_IsValid(saved) && SysWork_GetPlace() != 0x65) {
                func_0201bfb4();
            } else if (event->flags & 0x2000) {
                Story_LoadGoHomeScript();
                event->flags = 0;
            } else if (event->flags & 0x4000) {
                Story_LoadGoToScript(0x4000, 0);
                event->flags = 0;
            } else if (event->flags & 0x8000) {
                Story_LoadGoToScript(0x8000, 0);
            } else if (event->flags & 0x10000) {
                Story_LoadGoToScript(0x10000, 0);
            } else if (event->flags & 0x20000) {
                Story_LoadGoToScript(0x20000, 0);
            } else {
                event->flags = 0;
                event->chapterScript = 0;
                Ov000_RunScriptFile(data_020c5d90);
            }
            if (Duelist_IsSpirit(saved))
                sys->hideWindow = 1;
            else
                sys->showWindow = 1;
            SysWork_SetDuelist(0);
        }
        event->trigger = 0;
        event->noEvent = 0;
        break;
    }
    return (char *)event;
}
