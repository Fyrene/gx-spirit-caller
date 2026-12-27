/* CH14_3_0 uses SetNextMode(10). Test the Academy exit independently. */
#include "deck/game/ov006_core.h"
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
#define CHECK(x) do { if (!(x)) { fprintf(stderr,"tuning %d: %s\n",__LINE__,#x); return 1; } } while (0)

int main(int argc,char **argv) {
    CHECK((argc == 4 || argc == 5) && card_open_eur(argv[1]) && duel_script_data_load(argv[2]));
    int edit = argc == 5;
    CHECK(!edit || !strcmp(argv[4],"edit"));
    CHECK(pc_backup_open_readonly(argv[3]) && Save_CheckBackup() && Save_Read());
    void *sdat = func_02006c0c("sound/sound_data.sdat",4,0);
    CHECK(sdat && pc_effect_attach(sdat,card_length(sdat)));
    void *sounds = func_02006c0c("sound/ds_data_hed.sdat",4,0);
    CHECK(sounds && pc_sound_open(sounds,card_length(sounds),pc_effect_driver()));
    gSharedState.version = 2;
    int mode = 8;
    memcpy((char *)&gSharedState+0xb64,&mode,sizeof mode);
    SysWork_SetNextScene(10);
    CHECK(pc_finish_map_exit() && pc_scene_mode() == 12 && pc_current_scene() == Ov006_RunDeckTuneScene);
    Deck before = {0}, after = {0}, duel = {0};
    pc_get_player_deck(&before);
    static PcSurface main_screen;
    static PcScreen sub;
    size_t bad = 0;
    int frame;
    for (frame = 0; frame < 900; ++frame) {
        ++gSharedState.frame;
        int buttons = edit && (frame == 120 || frame == 180) ? KEY_A :
                      frame == 420 ? KEY_B : frame > 470 && frame%24 == 0 ? KEY_A : 0;
        CHECK(!pc_duel_step(buttons,0,0,0));
        if (frame == 60 || frame == 300) {
            int moved = edit && frame == 300;
            CHECK(gOv006_CardStore.amounts[LIST_DECK] == 43 - moved);
            CHECK(gOv006_CardStore.amounts[LIST_TRUNK] == 85 + moved);
        }
        if (pc_scene_mode() != 12) break;
        CHECK(pc_present_duel(&main_screen,&sub,&bad));
        pc_audio_silent_tick();
        CHECK(pc_finish_tick());
    }
    CHECK(frame < 900 && pc_scene_mode() == 8);
    Duel_GetDeck(0,&duel);
    pc_get_player_deck(&after);
    printf("tuning returned at %d, duel %d, player %d\n",frame,duel.deckCount,after.deckCount);
    CHECK(!memcmp(&before,&after,sizeof before) && duel.deckCount == 43 - edit);
    CHECK(!memcmp(duel.deck,gOv006_CardStore.packed.deck,duel.deckCount*sizeof(u16)));
    CHECK(pc_backup_close());
    pc_sound_close();
    pc_effect_detach();
    return 0;
}
