#include "game/ov021_core.h"
#include "card.h"
#include <stdint.h>
#include <string.h>

DuelCardTables gOv021_GameText;
StaffRoll gOv021_StaffRoll;
_Alignas(4) char gOv021_FontBuffer[0x80000];
int gOv021_RollLines[ROLL_LINES];
char *gOv021_RollTextsJapanese[ROLL_TEXTS], *gOv021_RollTextsEnglish[ROLL_TEXTS];
const char gOv021_CardPathFormat[] = "/card128/%04d.5tx";
const char gOv021_ScoreFormat[] = "%s: %d";

/* The two reference tables share some strings. Preserve that identity,
 * and keep the entire text block alive until both scripts are closed. */
enum { BASE = 0x021aa4a0, TEXT_BASE = 0x021abeb8, TEXT_END = 0x021ac874 };
static char text[TEXT_END-TEXT_BASE];

static int resolve(uint32_t address, char **names) {
    uint32_t refs[ROLL_TEXTS];
    if (!card_overlay_data(21,address-BASE,refs,sizeof refs)) return 0;
    for (int i = 0; i < ROLL_TEXTS; i++) {
        if (refs[i] < TEXT_BASE || refs[i] >= TEXT_END) return 0;
        names[i] = text + (refs[i] - TEXT_BASE);
        if (!memchr(names[i],0,TEXT_END-refs[i])) return 0;
    }
    return 1;
}
int pc_credits_resources(void) {
    char path[sizeof gOv021_CardPathFormat], score[sizeof gOv021_ScoreFormat];
    if (!duel_script_header(PC_CREDIT_PAIRS) || !duel_script_header(PC_CREDIT_ROLL) ||
        !card_overlay_data(21,TEXT_BASE-BASE,text,sizeof text) ||
        !resolve(0x021ac8a0,gOv021_RollTextsEnglish) ||
        !resolve(0x021ac9e0,gOv021_RollTextsJapanese) ||
        !card_overlay_data(21,0x021ace58-BASE,path,sizeof path) ||
        !card_overlay_data(21,0x021ace6c-BASE,score,sizeof score) ||
        memcmp(path,gOv021_CardPathFormat,sizeof path) ||
        memcmp(score,gOv021_ScoreFormat,sizeof score) ||
        !card_overlay_data(21,0x021acb20-BASE,gOv021_RollLines,sizeof gOv021_RollLines))
        return 0;
    for (int i = 0; i < ROLL_LINES; ++i)
        if (gOv021_RollLines[i] < -1 || gOv021_RollLines[i] >= ROLL_TEXTS) return 0;
    gOv021_Credits = (Credits){0};
    gOv021_GameText = (DuelCardTables){0};
    return 1;
}
