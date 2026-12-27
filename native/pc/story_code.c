#include "story_code.h"
#include "card.h"
#include <stdlib.h>

const char *gOv000_ScriptNames[] = {
    "NOBTL", "BEBTL", "WIN", "LOSE", "DRAW", "FASTINP", "GETCLOTH", "GETSPDUEL",
    "TOROKU", "PLZRECIP", "PLZCARD", "PLZCARD2", "GETBCLOTH", "GETNCLOTH", "REGIST"
};
const char gOv000_ScriptFormat[] = "/BSC/%s.bysc";
const char gOv000_ChapterScriptFormat[] = "/BSC/CH%02d_%d_%d.bysc";
const char gOv000_ScriptFolderFormat[] = "/BSC/%s";
const char gOv000_NoEventScript[] = "SYSMSG_ACDM_NO_EVENT.bysc";
const char gOv000_DuelistScriptFormat[] = "/BSC/U%02d_S%04d_%s.bysc";
const char gOv000_PlainScriptFormat[] = "/BSC/U%02d_S0000_%s.bysc";
u16 gOv000_DuelistChapters[94][16];

void pc_load_script_index(void) {
    if (!card_overlay_data(0, 0xb35c, gOv000_DuelistChapters, sizeof gOv000_DuelistChapters))
        abort();
    for (int i = 0; i < 94; ++i)
        if (gOv000_DuelistChapters[i][15])
            abort();
}

/* The EUR event stored a script pointer in the first four bytes.
 * Only the main event owns a pending script. Copies used for lookahead
 * are 32-byte values and must never duplicate ownership. */
static Instruction *pending;
void pc_queue_story_code(void *code) {
    if (pending)
        abort();
    SCRIPT_WORK()->scriptRef = 0;
    pending = code;
}
Instruction *pc_take_story_code(void) {
    if (SCRIPT_WORK()->scriptRef)
        abort();
    Instruction *code = pending;
    pending = NULL;
    return code;
}

extern char data_020c5ce4[], data_020c5cf4[], data_020c5d08[], data_020c5d20[];
extern char data_020c5d38[], data_020c5d4c[], data_020c5d60[], data_020c5d78[];
extern void Story_Advance(unsigned int n);

int Story_LoadGoHomeScript(void) {
    pc_queue_story_code(Ov000_LoadScriptByName(data_020c5ce4));
    return 1;
}

int Story_LoadGoToScript(int flags, int sub) {
    if (flags & 0x4000) {
        pc_queue_story_code(Ov000_LoadScriptByName(data_020c5cf4));
    } else if (flags & 0x8000) {
        if (sub) {
            pc_queue_story_code(Ov000_LoadScriptByName(data_020c5d08));
        } else {
            pc_queue_story_code(Ov000_LoadScriptByName(data_020c5d20));
        }
        SYSTEM_WORK()->storyStep = 4;
    } else if (flags & 0x10000) {
        if (sub) {
            pc_queue_story_code(Ov000_LoadScriptByName(data_020c5d38));
        } else {
            pc_queue_story_code(Ov000_LoadScriptByName(data_020c5d4c));
        }
        SYSTEM_WORK()->storyStep = 3;
    } else if (flags & 0x20000) {
        if (sub) {
            pc_queue_story_code(Ov000_LoadScriptByName(data_020c5d60));
            SYSTEM_WORK()->storyStep = 3;
        } else {
            pc_queue_story_code(Ov000_LoadScriptByName(data_020c5d78));
            SYSTEM_WORK()->storyStep = 4;
        }
    }
    return 1;
}

void Story_StartChapterScript(void) {
    pc_queue_story_code(Ov000_LoadChapterScript(SCRIPT_WORK()->chapterScript));
    Story_Advance(1);
}
