#include "game/ov021_core.h"

#include "story_scene.h"
#include "janken/entry.h"
#include "geometry_buffer.h"
#include <stdlib.h>

/* Runs the current step. Returns 1 when the credits are over and no other scene follows. */
int Ov021_RunCreditsScene(void) {
    Ov021Step step = gOv021_CreditsSteps[gOv021_Credits.step];

    if (step != 0) {
        if (step() != 0) {
            gOv021_Credits.unk4 = 0;
        }
        return 0;
    }
    if (gSharedState.creditsByPassword == 0) {
        return 1;
    }
    pc_geometry_release();
    pc_geometry_begin();
    if (!pc_password_resources()) abort();
    Scene_SetFunction(Ov009_RunPasswordScene);
    return 0;
}

void pc_discard_credits(void) {
    if (gOv021_Credits.step == STEP_RUN || gOv021_Credits.step == STEP_FINISH)
        Ov021_FinishCredits();
    if (gOv021_Credits.step == STEP_FREE || gOv021_Credits.step == STEP_START)
        Ov021_FreeTexts();
}
