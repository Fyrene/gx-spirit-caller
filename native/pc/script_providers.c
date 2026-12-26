#include <stddef.h>
#include "script_providers.h"
#include "script_data.h"
/* ScriptPlayer_Update, Script_CreateObjects, Script_UpdateAll, Script_DrawAll
 * and ScriptPlayer_Finish. All providers are mandatory at link time.
 * Script_InitShared runs before the per-kind initialization loop. */
const PcScriptPools pc_script_pools = {
    .init = {NULL, func_02023274, func_02023f7c, func_02024430, func_02026fd8, func_020285bc,
             func_0202a1cc},
    .create = {func_02021c30, func_020234f8, func_02024024, func_02024574, func_020270d0, func_02028790,
               func_0202a27c},
    .release = {func_02021cbc, func_02023574, func_020240a0, func_020245e8, func_02027144,
                func_02028804, func_0202a2f8},
    .finish = {func_02021bac, func_02023478, func_02023fec, func_020244e8, func_02027048, func_020286a0,
               func_0202a240},
    .shutdown = func_02023188};
extern int ScriptObject_RunCommand(void *);
const PcScriptOps pc_script_ops = {.update = {ScriptObject_RunCommand, func_0202359c, func_020240bc, func_02024630,
                                              func_02027180, func_0202884c, func_0202a320},
                                   .draw = {NULL, func_02023a68, func_020242d4, func_02025678,
                                            func_02027738, func_02029204, func_0202a718},
                                   .close = Script_Close,
                                   .start = Script_Start,
                                   .pause = func_0202142c,
                                   .reference = duel_command_ref};

#include "script_light.h"
int func_020240bc(void *light) {
    return pc_update_light(light,&pc_script_pools);
}
#include "script_screen.h"
int func_0202a320(void *screen) {
    return pc_update_screen(screen,&pc_script_pools);
}
#include "script_camera.h"
int func_0202359c(void *camera) {
    return pc_update_camera(camera, &pc_script_pools);
}
#include "card_model.h"
int func_02024630(void *card) {
    return pc_update_card(card, &pc_script_pools);
}
#include "script_bg.h"
int func_02027180(void *bg) {
    return pc_update_bg(bg, &pc_script_pools);
}
