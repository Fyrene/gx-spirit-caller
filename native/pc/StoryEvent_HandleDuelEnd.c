#include "chapter_state.h"
#include "story_code.h"

#include "game/system_work.h"
/* This caller passes kind in r0, forwarded to Duelist_GetPerson by Recipe_UnlockOfDuelist. */
extern int Recipe_UnlockOfDuelist(int kind);
extern void Mail_SendFromDuelist(int a0);
extern void Duelist_SetPlaceVisible(int a0, int b);
extern int Story_GetChapter(void);
extern int Story_GetPart(void);
extern int Duelist_GetPerson(int x);
extern int Duelist_IsSpirit(int id);
extern void Duelist_SetRecipeReceived(int a, unsigned int b);
extern void Duelist_GiveClosetItem(int id, int value);
extern int Duelist_ListClosetItems(int id, unsigned char *out);
extern unsigned int Duelist_GetMissingItems(int id);
extern void StoryEvent_Prepare(char *self);
extern void Story_LoadResultScript(ScriptWork *state);
extern void Duelist_GiveCard(ScriptWork *obj, int kind);

void StoryEvent_HandleDuelEnd(ScriptWork *obj) {
    unsigned int events, kind;
    int a, b;

    GetSystemWork();
    obj->trigger = 7;
    StoryEvent_Prepare((char *)obj);
    events = obj->flags;
    kind = obj->duelist;
    if (events == 0) {
        if (Duelist_IsSpirit(kind)) {
            a = Story_GetChapter();
            b = Story_GetPart();
            pc_queue_story_code(Ov000_LoadScript(a, b, kind, 2));
        } else {
            Story_LoadResultScript(obj);
        }
    } else if (events & 2) {
        unsigned char values[2];
        unsigned int mask = Duelist_GetMissingItems(kind);
        int choice, mode;

        Duelist_ListClosetItems(kind, values);
        choice = (mask & 1) ? 1 : 2;
        if (Duelist_GetPerson(kind) == 5) {
            mode = (choice & 1) ? 12 : 13;
        } else {
            mode = values[choice - 1] >= 16 ? 7 : 6;
        }
        Duelist_GiveClosetItem(kind, choice);
        a = Story_GetChapter();
        b = Story_GetPart();
        pc_queue_story_code(Ov000_LoadScript(a, b, kind, mode));
    } else if (events & 4) {
        a = Story_GetChapter();
        b = Story_GetPart();
        pc_queue_story_code(Ov000_LoadScript(a, b, kind, 8));
        Duelist_SetPlaceVisible(kind, 1);
        Mail_SendFromDuelist(kind);
    } else if (events & 8) {
        Recipe_UnlockOfDuelist(kind);
        Duelist_SetRecipeReceived(kind, 1);
        a = Story_GetChapter();
        b = Story_GetPart();
        pc_queue_story_code(Ov000_LoadScript(a, b, kind, 9));
    } else if (events & 0x10) {
        Duelist_GiveCard(obj, kind);
    } else if (events & 0x20) {
        Spirit_Obtain(kind);
        a = Story_GetChapter();
        b = Story_GetPart();
        pc_queue_story_code(Ov000_LoadScript(a, b, kind, 14));
    }
}
