/* SaveGame(): waits for the end of the text, then saves. If Save_CheckBackup finds the saved data
 * wrong, the scene ends with an error message. */
#include "game/ov000_story.h"

#include "game_save.h"
#include "janken/entry.h"
#include <stdio.h>
#include <stdlib.h>

/* The original error screen is not available in the PC scene table. */
static int ErrorScreen_HaltOnRead(void) {
    fputs("Campaign backup unavailable or invalid. No automatic recovery.\n", stderr);
    abort();
}

int Ov000_CmdSaveGame(void) {
    Script *script = &gOv000_Script;

    if (Ov000_HasTextLeft()) {
        return 0;
    }
    if (!Save_CheckBackup()) {
        Scene_SetFunction(ErrorScreen_HaltOnRead);
    }
    script->state.isSaved = Save_Write();
    return 1;
}

/* gSaveState word zero is a flag used by Main_RunLoop on lid closure.
 * Keep it independent of the persistent player image. */
static int sleep_disabled;
void Sleep_SetDisabled(int value) { sleep_disabled = value; }
int Sleep_IsDisabled(void) { return sleep_disabled; }
