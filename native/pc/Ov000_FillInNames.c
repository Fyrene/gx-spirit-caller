/* A copy of a text with names in the place of the tags for the player, two cards and a pack. */
#include <string.h>

#include "game/ov000_story.h"

/* Game text: the name for a player whose own one is in another language */
#define TEXT_PLAYER 0x33

char gOv000_PlayerNameTag[] = "PLAYER_NAME()";
char gOv000_OwnCardTag[] = "OWNCARD()";
char gOv000_YourCardTag[] = "YOURCARD()";
char gOv000_YourPackTag[] = "YOURPACK()";

char *Ov000_FillInNames(char *text) {
    ScriptWork *work = SysWork_GetStoryEvent();
    char *copy = Memory_AllocForGroup(Ov000_GetTextLength2(text) + 0x80, -4, 0);
    char *name;
    int from, to;

    copy[0] = 0;
    from = to = 0;
    while (text[from]) {
        switch (text[from]) {
        case 'P':
            if (!strncmp(&text[from], gOv000_PlayerNameTag, 13)) {
                if (gSave.nameLanguage == gSave.language) {
                    name = gSave.name;
                } else {
                    name = GameText_Get(TEXT_PLAYER);
                }
                strcpy(copy + to, name);
                to += Ov000_GetTextLength2(name);
                from += 13;
                continue;
            }
            break;
        case 'O':
            if (!strncmp(&text[from], gOv000_OwnCardTag, 9)) {
                CardData_Load(gSave.language);
                name = Card_GetName(work->ownCard);
                strcpy(copy + to, name);
                to += Ov000_GetTextLength2(name);
                from += 9;
                CardData_Free();
                continue;
            }
            break;
        case 'Y':
            if (!strncmp(&text[from], gOv000_YourCardTag, 10)) {
                CardData_Load(gSave.language);
                name = Card_GetName(work->yourCard);
                strcpy(copy + to, name);
                to += Ov000_GetTextLength2(name);
                from += 10;
                CardData_Free();
                continue;
            }
            if (!strncmp(&text[from], gOv000_YourPackTag, 10)) {
                PackText_LoadNames(gSave.language);
                name = PackText_GetName(work->yourPack);
                strcpy(copy + to, name);
                to += Ov000_GetTextLength2(name);
                from += 10;
                PackText_Free();
                continue;
            }
            break;
        }
        copy[to++] = text[from++];
    }
    copy[to] = 0;
    return copy;
}
