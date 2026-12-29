#include <stddef.h>
#include "script_providers.h"
#include "script_data.h"
/* ScriptPlayer_Update, Script_CreateObjects, Script_UpdateAll, Script_DrawAll
 * and ScriptPlayer_Finish. All providers are mandatory at link time.
 * Script_InitShared runs before the per-kind initialization loop. */
const PcScriptPools pc_script_pools = {
    .init = {NULL, Script_InitCameraPool, Script_InitLightPool, Script_InitModelPool, Script_InitBackgroundPool, Script_InitSpritePool,
             Script_InitEffectPool},
    .create = {Script_CreateSharedObject, Script_CreateCamera, Script_CreateLightSet, Script_CreateModel, Script_CreateBackground, Script_CreateSprite,
               Script_CreateEffect},
    .release = {Script_ReleaseSharedObject, Script_ReleaseCamera, Script_ReleaseLightSet, Script_ReleaseModel, Script_ReleaseBackground,
                Script_ReleaseSprite, Script_ReleaseEffect},
    .finish = {Script_ClearSharedObjects, Script_FreeCameraPool, Script_FreeLightPool, Script_FreeModelPool, Script_FreeBackgroundPool, Script_FreeSpritePool,
               Script_FreeEffectPool},
    .shutdown = LoadQueue_Reset};
extern int ScriptObject_RunCommand(void *);
const PcScriptOps pc_script_ops = {.update = {ScriptObject_RunCommand, Script_UpdateCamera, Script_UpdateLights, Script_UpdateModel,
                                              Script_UpdateBackground, Script_UpdateSprite, Script_UpdateEffect},
                                   .draw = {NULL, Script_ApplyCamera, Script_ApplyLights, Script_DrawModel,
                                            Script_DrawBackground, Script_DrawSprite, Script_ApplyEffect},
                                   .close = Script_Close,
                                   .start = Script_Start,
                                   .pause = ScriptPlayer_PauseUpdates,
                                   .reference = duel_command_ref};

#include "script_light.h"
int Script_UpdateLights(void *light) {
    return pc_update_light(light,&pc_script_pools);
}
#include "script_screen.h"
int Script_UpdateEffect(void *screen) {
    return pc_update_screen(screen,&pc_script_pools);
}
#include "script_camera.h"
int Script_UpdateCamera(void *camera) {
    return pc_update_camera(camera, &pc_script_pools);
}
#include "card_model.h"
int Script_UpdateModel(void *card) {
    return pc_update_card(card, &pc_script_pools);
}
#include "script_bg.h"
int Script_UpdateBackground(void *bg) {
    return pc_update_bg(bg, &pc_script_pools);
}
