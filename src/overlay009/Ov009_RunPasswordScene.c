#include "game/scene.h"
#include "game/ov009_core.h"

/* Runs the current step. Returns 1 when all are done. */
int Ov009_RunPasswordScene(void) {
#ifdef GX_DIRECT
    Ov009Step step = gOv009_PasswordSteps[gOv009_Password.step];
#else
    Ov009Step step = gOv009_PasswordSteps.steps[gOv009_Password.step];
#endif

    if (step != 0) {
        if (step() != 0) {
            gOv009_Password.step += 1;
            gOv009_Password.unk4 = 0;
        }
        return 0;
    }
    return 1;
}
