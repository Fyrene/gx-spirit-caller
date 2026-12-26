#include "game/ov003_core.h"
#include "janken/entry.h"
#include "story_scene.h"

static int play_janken(void) {
    static PcSurface main;
    static PcScreen sub;
    size_t bad = 0;
    Janken *j = &gOv003_Janken;
    JankenData *d = &gOv003_SceneState;
    int update = 0;
    FILE *images = getenv("GX_JANKEN_SCREENS") ? fopen(getenv("GX_JANKEN_SCREENS"), "wb") : NULL;
    CHECK(!getenv("GX_JANKEN_SCREENS") || images);
    CHECK(gSharedState.firstPlayer == FIRST_PLAYER_WINNER && gSharedState.duelStep == 0);
    if (getenv("GX_EXPECT_STACK")) {
        unsigned char stack[132];
        FILE *file = fopen(getenv("GX_EXPECT_STACK"), "rb");
        CHECK(file && fread(stack, sizeof stack, 1, file) == 1 && !fclose(file));
        CHECK(pc_scene_mode() == 52 && !memcmp(stack, (unsigned char *)&gSave + 0x9b8, sizeof stack));
        CHECK(gSharedState.unkbbc[1] == 69 && gSharedState.unkbc4[1] == 123);
        CHECK(gSharedState.unkb84 == 21 && gSharedState.frame == 43557);
    }
    for (int tick = 0; tick < 1600; ++tick) {
        int playing = pc_current_scene() == Ov003_RunJankenScene && d->scene.step == 1;
        unsigned key = playing && update >= 109 && (update - 109) % 90 == 0 ? KEY_A : 0;
        int start_frame = gSharedState.frame;
        CHECK(!pc_duel_step(key, 0, 0, 0));
        if (gSharedState.duelStep == 3) {
            CHECK(gSharedState.frame == start_frame + 3);
            if (getenv("GX_EXPECT_STACK"))
                CHECK(gSharedState.frame == 44109);
            CHECK(update && (unsigned)gSharedState.firstPlayer < 2);
            if (images)
                CHECK(!fclose(images));
            fprintf(stderr, "Janken complete after %d updates, first %d, seed %u\n",
                    update, gSharedState.firstPlayer, gSharedState.random);
            return 0;
        }
        if (playing) {
            fprintf(stderr, "update %d %u %u %u %u %u %u %u %u %u %u %u %u %u %u %u %u\n",
                    update + 43441, gSharedState.frame, gSharedState.duelStep, gSharedState.firstPlayer,
                    data_02102aa0, gSave.looks, j->state, j->step, j->phase, j->timer, j->hand,
                    j->opponentHand, j->figureX, d->playerHand, d->opponentHand, d->order, d->result);
            ++update;
        }
        CHECK(pc_present_duel(&main, &sub, &bad));
        if (playing && images)
            CHECK(fwrite(pc_visible_display(), sizeof(PcDisplay), 1, images) == 1);
        CHECK(pc_finish_tick());
    }
    return 1;
}
