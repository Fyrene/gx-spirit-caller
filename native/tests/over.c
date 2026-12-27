/* SetNextMode(7), scenario defeat. Test the Academy exit independently. */
#include "game/ov022_core.h"
#include "controls.h"
#include "duel_host.h"
#include "story_scene.h"
#include "save/game_save.h"
#include "card.h"
#include "card_storage.h"
#include "effect_audio.h"
#include "script_data.h"
#include "janken/entry.h"
#include <stdio.h>
#include <string.h>
extern void SysWork_SetNextScene(int);
#define CHECK(x) do { if (!(x)) { fprintf(stderr,"game over %d: %s\n",__LINE__,#x); return 1; } } while (0)

int main(int argc,char **argv) {
    CHECK(argc >= 4 && argc <= 6 && card_open_eur(argv[1]) && duel_script_data_load(argv[2]));
    int skip = argc >= 5;
    CHECK(!skip || !strcmp(argv[4],"skip"));
    CHECK(pc_backup_open_readonly(argv[3]) && Save_CheckBackup() && Save_Read());
    if (argc == 6) {
        CHECK(!strcmp(argv[5],"4") || !strcmp(argv[5],"5"));
        gSave.language = argv[5][0] - '0';
    }
    void *sdat = func_02006c0c("sound/sound_data.sdat",4,0);
    CHECK(sdat && pc_effect_attach(sdat,card_length(sdat)));
    void *sounds = func_02006c0c("sound/ds_data_hed.sdat",4,0);
    CHECK(sounds && pc_sound_open(sounds,card_length(sounds),pc_effect_driver()));
    gSharedState.version = 2;
    int mode = 8;
    memcpy((char *)&gSharedState+0xb64,&mode,sizeof mode);
    SysWork_SetNextScene(7);
    CHECK(pc_finish_map_exit() && pc_scene_mode() == 36 && pc_current_scene() == Ov022_RunGameOverScene);
    static PcSurface main_screen;
    static PcScreen sub;
    size_t bad = 0;

    int frame;
    for (frame = 0; frame < 1000; ++frame) {
        ++gSharedState.frame;
        int buttons = frame == 300 || (skip && frame == 420) ? KEY_B : 0;
        CHECK(!pc_duel_step(buttons,0,0,0));
        if (pc_scene_mode() != 36) break;
        if (frame == 310) {
            CHECK(gSharedState.step == 3 && gOv022_GameOver.messageWidth > 0);
            CHECK(gOv022_GameOver.cells[0].count && gOv022_GameOver.animationFile);
        }
        CHECK(pc_present_duel(&main_screen,&sub,&bad));
        pc_audio_silent_tick();
        CHECK(pc_finish_tick());
    }
    printf("game over returned at %d\n",frame);
    CHECK(frame < 1000 && pc_scene_mode() == 0 && pc_current_scene() == pc_request_first_scene);
    CHECK(!gOv022_GameOver.animationFile && !gOv022_GameOver.cellFile);
    CHECK(skip ? frame > 420 && frame < 460 : frame > 920);
    for (frame = 0; frame < 1000 && pc_scene_mode() != 2; ++frame) {
        CHECK(!pc_duel_step(0,0,0,0) && pc_finish_tick());
    }
    CHECK(pc_current_scene() == Ov018_RunTitleScene);
    CHECK(pc_backup_close());
    printf("title at %d\n",frame);
    pc_sound_close();
    pc_effect_detach();
    return 0;
}
