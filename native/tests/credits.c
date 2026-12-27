/* Isolated Academy exit via story mode 8. Only write a fresh copy. */
#include "story_scene.h"
#include "janken/entry.h"
#include <string.h>
extern void SysWork_SetNextScene(int);
#include "game/ov021_core.h"
#include "card.h"
#include "script_data.h"
#include "controls.h"
#include "effect_audio.h"
#include "geometry_buffer.h"
#include "duel_host.h"
#include "save/game_save.h"
#include <stdio.h>
#include "save/mail.h"
extern unsigned int Save_IsGameCleared(void);
static int cleared(void) {
    return Save_IsGameCleared() && (gSave.titles[1] & 2) &&
           Mail_Get(0) && Mail_Get(0)->kind == 119 && Mail_Get(1) && Mail_Get(1)->kind == 116;
}
#define CHECK(x) do { if (!(x)) { fprintf(stderr, "credits %d: %s\n",__LINE__,#x); return 1; } } while (0)

int main(int argc,char **argv) {
    if (argc == 3 && !strcmp(argv[1],"read")) {
        CHECK(pc_backup_open_readonly(argv[2]) && Save_CheckBackup() && Save_Read());
        CHECK(cleared() && pc_backup_close());
        return 0;
    }
    CHECK((argc == 5 || argc == 6) && card_open_eur(argv[1]) && duel_script_data_load(argv[2]));
    int retry = argc == 6 && !strcmp(argv[5],"retry");
    int cancel = argc == 6 && !strcmp(argv[5],"cancel");
    CHECK(argc == 5 || retry || cancel);
    CHECK(pc_copy_campaign(argv[3],argv[4]) && Save_CheckBackup() && Save_Read());
    if (retry) {
        CHECK(pc_backup_close() && pc_backup_open_readonly(argv[4]));
        CHECK(Save_CheckBackup() && Save_Read() && !pc_backup_writable());
    }
    void *sdat = func_02006c0c("sound/sound_data.sdat",4,0);
    CHECK(sdat && pc_effect_attach(sdat,card_length(sdat)));
    void *sounds = func_02006c0c("sound/ds_data_hed.sdat",4,0);
    CHECK(sounds && pc_sound_open(sounds,card_length(sounds),pc_effect_driver()));
    gSharedState.version = 2;
    int mode = 4;
    memcpy((char *)&gSharedState+0xb64,&mode,sizeof mode);
    Scene_Push();
    mode = 8;
    memcpy((char *)&gSharedState+0xb64,&mode,sizeof mode);
    SysWork_SetNextScene(8);
    CHECK(pc_finish_map_exit() && pc_scene_mode() == 34 && pc_current_scene() == Ov021_RunCreditsScene);
    int frame, step = -1;
    static PcSurface main_screen;
    static PcScreen sub;
    size_t bad = 0;
    int score = 0, deals = 0;
    for (frame = 0; frame < 12000; ++frame) {
        ++gSharedState.frame;
        /* Try each combination by touch, independent of the shuffled cards. */
        int tick = frame-120, tile = 0, touch = 0;
        for (int a = 0; a < TILES; ++a) {
            for (int b = a+1; b < TILES; ++b, tick-=140) {
                if (tick == 0 || tick == 40) {
                    touch = 1;
                    tile = tick ? b : a;
                }
            }
        }
        if (step != gOv021_Credits.step) {
            step = gOv021_Credits.step;
            fprintf(stderr,"step %d at %d, cards %d\n",step,frame,gOv021_PairGame.cardListCount);
        }
        if (step == STEP_RUN) CHECK(gOv021_PairGame.cardListCount >= PAIRS);
        CHECK(!pc_duel_step(frame > 7000 && frame % 12 == 0 ? KEY_A : 0,
                            touch,32+48*(tile%COLUMNS),60+72*(tile/COLUMNS)));
        if (pc_scene_mode() != 34) break;
        if (step == STEP_RUN) {
            if (gOv021_PairGame.score != score) {
                score = gOv021_PairGame.score;
                fprintf(stderr,"score %d at %d\n",score,frame);
            }
            if (gOv021_PairGame.delay == 60) deals++;
        }
        if (frame % 40 == 0) CHECK(pc_present_duel(&main_screen,&sub,&bad));
        pc_audio_silent_tick();
        CHECK(pc_finish_tick());
    }
    CHECK(frame < 12000 && step == STEP_END);
    fprintf(stderr,"deals %d, pairs %d\n",deals,score);
    CHECK(deals && score && pc_scene_mode() == 38 && pc_current_scene() == Ov006_RunClearSaveScene);
    CHECK(cleared());
    int last = -1, retries = 0, writes = 0, saved = 0;
    for (frame = 0; frame < 1000; ++frame) {
        if (IsDialogOpen(&gOv006_Dialog) && last != gOv006_Dialog.number) {
            last = gOv006_Dialog.number;
            retries += last == DIALOG_SAVE_AGAIN;
            writes += last == DIALOG_SAVING;
            saved += last == DIALOG_SAVED;
        }
        CHECK(!pc_duel_step(frame % 24 == 0 ? (cancel || retries >= 2 ? KEY_B : KEY_A) : 0,0,0,0));
        if (pc_scene_mode() != 38) break;
        CHECK(pc_present_duel(&main_screen,&sub,&bad));
        pc_audio_silent_tick();
        CHECK(pc_finish_tick());
    }
    CHECK(frame < 1000 && pc_scene_mode() == 0 && pc_current_scene() == pc_request_first_scene);
    printf("clear dialog finished at %d\n",frame);
    for (frame = 0; frame < 1000 && pc_scene_mode() != 2; ++frame) {
        CHECK(!pc_duel_step(0,0,0,0) && pc_finish_tick());
    }
    CHECK(pc_current_scene() == Ov018_RunTitleScene);
    printf("saving %d, retry %d, saved %d\n",writes,retries,saved);
    CHECK(writes == (retry ? 2 : !cancel) && retries == (retry ? 2 : 0));
    CHECK(saved == (!retry && !cancel));
    CHECK(Save_Read() && (cancel || retry ? !Save_IsGameCleared() : cleared()));
    CHECK(pc_backup_close());
    printf("title at %d, cleared %u\n",frame,Save_IsGameCleared());
    pc_sound_close();
    pc_effect_detach();
    return 0;
}
