#ifdef GX_ALSA
#include "effect_output.h"
#endif
#include "duel_host.h"
#include "story_scene.h"
#include "game/scene2d.h"
#include "game/ov000_story.h"
#include "game/ov011_core.h"
#include "scene_random.h"
#include "save/game_save.h"
#include "effect_audio.h"
#include "card.h"
#include "records.h"
#include "script_data.h"
#include <stdio.h>
#ifdef GX_LCD_HASH
extern int test_hash_display(const PcDisplay *);
#endif
static int emit_display(FILE *out) {
#ifdef GX_LCD_HASH
    if (out == stdout)
        return test_hash_display(pc_visible_display());
#endif
    return fwrite(pc_visible_display(), sizeof(PcDisplay), 1, out) == 1;
}
#include "game/ov002_duel.h"
#include <string.h>
extern void trace_password(int tick);
#include "menu/menu.h"
#include "board_message.h"
#include "command_queue.h"
extern PcCommandQueue gOv002_CommandQueue;
extern void trace_shop(int tick);
extern void trace_mail(int tick, int mode);
extern void trace_closet(int tick);
extern void trace_pda(int tick);
extern void trace_lesson(int tick, int mode);
extern void trace_deck(int tick);
extern void trace_card_menus(int tick, int mode);
extern Ov002Duel gOv002_Duel;
extern unsigned short SysWork_GetDay(void);
extern unsigned Duel_GetOpponentSummonFlagForThreeCards(void);
extern int SysWork_GetPlace(void);
extern int Story_GetChapter(void);
extern int Story_GetPart(void);
#include <stdlib.h>
#define CHECK(x) do { if (!(x)) { fprintf(stderr,"title line %d failed: %s\n",__LINE__,#x);return 1; } } while (0)
int main(int argc, char **argv) {
    CHECK((argc == 5 || argc == 6) && duel_script_data_load("pc-scripts.bin") && duel_check_input_contracts());
    CHECK(duel_records_load("duel-records.bin") && card_open_eur(argv[1]));
    CHECK(argc == 6 ? pc_copy_campaign(argv[5], argv[2]) : pc_backup_create(argv[2]));
    const uint16_t name[] = {'D','e','S','m','u','M','E'};
    int boot = getenv("GX_TEST_BOOT") != NULL;
    int rng_trace = getenv("GX_TEST_RNG") != NULL;
#ifdef CAMPAIGN_FIXTURE
    /* Test copies only. No activation switch in the game or title-run. */
    CHECK(boot && argc == 6);
    int pending = 0;
#endif
    CHECK(pc_set_owner(2, name, 7) && (boot ? pc_start_boot() : pc_start_title()));
    void *sdat = func_02006c0c("sound/sound_data.sdat",4,0);
    CHECK(sdat && pc_effect_attach(sdat,card_length(sdat)));
    CHECK(pc_begin_duel(pc_audio_driver()));
    if (getenv("GX_AUDIO_INVENTORY")) {
        PcAudioInventory a = pc_audio_inventory();
        printf("SDAT sequences %u simple %u compound %u streams %u unavailable %u\n",
            a.sequences,a.simple,a.compound,a.streams,a.unavailable);
    }
#ifdef GX_ALSA
    int output = getenv("GX_ALSA_DEVICE") != NULL;
    if (output) CHECK(pc_output_open());
#endif
    FILE *frames = NULL;
#ifdef GX_LCD_HASH
    if (!strcmp(argv[3], "--lcd-sha256")) {
        CHECK(!getenv("GX_AUDIO_INVENTORY"));
        frames = stdout;
    } else
#else
    if (!strcmp(argv[3], "--rgb555-stdout")) {
        CHECK(!getenv("GX_AUDIO_INVENTORY"));
        frames = stdout;
    } else
#endif
    if (strcmp(argv[3], "-")) {
        frames = fopen(argv[3], "wb");
        CHECK(frames);
    }
    unsigned board = 0;
    int previous_day = -1;
    static PcSurface main_screen;
    static PcScreen sub;
    int count = atoi(argv[4]);
    CHECK(count > 0 && count <= 100000);
    for (int tick = boot ? 0 : -7; tick < count; ++tick) {
        unsigned pad = 0;
        if (tick >= 0)
            CHECK(scanf("%u", &pad) == 1 && !(pad & ~(1023u | KEY_X | KEY_Y)));
        fprintf(stderr, "tick %d mode %d step %d result %d pc %d\n", tick, pc_scene_mode(),
                gSharedState.step, gSharedState.result, gOv000_Script.state.pc);
        int mode = pc_scene_mode();
        /* Password state is observed after polling and scene execution,
         * like the independent post-retro_run sample. */
        if (mode == 10 && getenv("GX_TEST_DECK"))
            trace_deck(tick);
        if ((mode == 16 || mode == 18 || mode == 20) && getenv("GX_TEST_DECK"))
            trace_card_menus(tick, mode);
        if ((mode == 30 || mode == 6) && getenv("GX_TEST_MAIL"))
            trace_mail(tick, mode);
        if ((mode == 26 || mode == 28) && pc_duel_stage() != 3 && getenv("GX_TEST_LESSONS"))
            trace_lesson(tick, mode);
        if (mode == 50 && getenv("GX_TEST_PDA"))
            trace_pda(tick);
        if (mode == 48 && getenv("GX_TEST_PDA"))
            trace_closet(tick);
        if (mode == 24 && (pad || tick % 30 == 0))
            trace_shop(tick);
        if (getenv("GX_TEST_INVENTORY") && (mode == 4 || mode == 6 || mode == 8 || mode == 24)
            && (tick % 100 == 0 || tick == count - 1)) {
            fprintf(stderr, "inventory %d %u %u %u %u ", tick, gSave.points,
                    gSave.packs[0].stock, gSave.spentAtTome, gSave.spentElsewhere);
            for (unsigned i = 0; i < 1460 / 2; i++)
                fprintf(stderr, "%02x", gSave.cardCounts[i]);
            fputc('\n', stderr);
        }
        if (mode == 6 && SysWork_GetDay() != previous_day) {
            previous_day = SysWork_GetDay();
            fprintf(stderr, "calendar %d day %d time %d pack %u/%u CRC %08x\n",
                    tick, previous_day, SysWork_GetTime(), (unsigned)gSave.packs[0].state,
                    (unsigned)gSave.packs[0].stock,
                    Save_GetChecksum((unsigned char *)gSave.packs, sizeof gSave.packs));
        }
        unsigned stage = pc_duel_stage();
        if (mode == 4 && (pad || !gSharedState.step || tick % 30 == 0)) {
            MapWork *m = &gOv011_Map;
            if (getenv("GX_TEST_SCHEDULE") && gSharedState.step == 2) {
                fprintf(stderr, "schedule %d time %u place %d level %u chapter %d/%d occupants",
                        tick, SysWork_GetTime(), SysWork_GetPlace(), (unsigned)gSave.level,
                        Story_GetChapter(), Story_GetPart());
                for (int place = PLACE_DUEL_ACADEMY; place <= PLACE_DRIED_WELL; ++place) {
                    int id = Ov011_GetDuelistInPlace(place);
                    if (id) fprintf(stderr, " %d=%d", place, id);
                }
                fputc('\n', stderr);
            }
            fprintf(stderr, "map %d frame %u pad %u view %d area %u player %u spot %u phase %u step %u pos %d/%d target %d/%d goal %u signal %u slot %d rng %016llx chapter %u/%u\n",
                    tick, (unsigned)gSharedState.frame, pad, m->view, m->area, m->playerArea,
                    m->spot, m->phase, m->step, m->playerX, m->playerY, m->targetX, m->targetY,
                    m->goalStep, m->signal, m->targetSlot, gRandom.state, gSave.system.chapter, gSave.system.part);
        }
        if (mode == 4 && gSharedState.step == 2 && tick % 300 == 0) {
            for (int i = 1; i < PEOPLE; ++i) {
                const MapPerson *person = &gOv011_People.people[i];
                if (person->present)
                    fprintf(stderr, "person %d slot %d kind %u id %u xy %d %d\n",
                            tick, i, person->kind, person->duelist, person->x >> 12, person->y >> 12);
            }
        }
        int loading = pc_board_loading_tick();
        if (boot)
            CHECK(tick == gSharedState.frame);
#ifdef CAMPAIGN_FIXTURE
        /* Supply only the terminal LP condition to the next ordinary turn
         * gate. Never call the result handler or alter reward/save data. */
        /* Chapter 33 checks the opponent's summon before accepting a win.
         * Let the AI play until the original command has set that flag. */
        if (mode == 52 && stage == 3 && !loading && !pending &&
            (gSave.system.chapter != 33 || Duel_GetOpponentSummonFlagForThreeCards())) {
            Ov002Duel *state = &gOv002_Duel;
            if ((state->turnCount || (state->phase == 1 && !state->turnPlayer)) &&
                state->idle && !state->over) {
                CHECK(!state->linked && !state->winner && state->players[0].lifePoints > 0
                      && state->players[1].lifePoints > 0);
                fprintf(stderr, "fixture %d turn %u opponent LP %d -> 0\n", tick,
                        (unsigned)state->turnCount, state->players[1].lifePoints);
                state->players[1].lifePoints = 0;
                pending = 1;
            }
        }
#endif
        int finished = pc_duel_step(pad, 0, 0, 0);
        if (rng_trace) {
            extern unsigned int gRandSeed;
            fprintf(stderr, "rng %d %u %d %d %d %016llx %u %u %u %u\n",
                    tick, (unsigned)gSharedState.frame, pc_scene_mode(), (int)gSharedState.step,
                    (int)pc_duel_stage(), gRandom.state, gRandSeed, (unsigned)gOv002_Duel.randomSeed,
                    pad, (unsigned)gSharedState.random);
        }
        if (pc_scene_mode() == 32 && getenv("GX_TEST_PASSWORD"))
            trace_password(tick);
        if (mode != pc_scene_mode() || stage != pc_duel_stage())
            fprintf(stderr, "transition %d frame %u mode %d stage %u first %u\n", tick,
                    (unsigned)gSharedState.frame, pc_scene_mode(), pc_duel_stage(),
                    (unsigned)gSharedState.firstPlayer);
        if (loading || (stage < 3 && pc_duel_stage() == 3)) {
            if (boot && frames)
                CHECK(emit_display(frames));
            board = 0;
            continue;  /* pc_start_board already serviced its VBlanks. */
        }
        if (stage == 3) {
            const Ov002Duel *duel = &gOv002_Duel;
            ++board;
            if (getenv("GX_TEST_QUEUE")) {
                const PcCommandQueue *q = &gOv002_CommandQueue;
                const BoardMessage *m = &gOv002_DuelEffects;
                fprintf(stderr, "queue %d %u %u %u %u %u %u %u %u %u\n",
                        tick, q->current.number, q->current.kind, q->count, (unsigned)q->active,
                        (unsigned)q->next, (unsigned)duel->commandState, (unsigned)m->mode,
                        (unsigned)m->step, (unsigned)m->timer);
            }
            if (getenv("GX_TEST_COMMANDS")) {
                const PcMenu *m = pc_menu_state();
                if (getenv("GX_TEST_REWARDS") && m->mode == 11)
                    fprintf(stderr, "reward %d %d %d %d %d %d %d %d %d %u %u\n",
                            tick, m->active, m->mode, m->count, m->scroll, m->total, m->f50,
                            m->f54, m->f58, gSave.experience, gSave.points);
                fprintf(stderr, "command %d %u %d %d %d %d %d %d %d %d %d %d %d %d %d %d %d",
                        tick, (unsigned)duel->turnCount, duel->turnPlayer, duel->phase,
                        duel->requestActive, duel->requestKind, duel->selectedArea, duel->selectedIndex,
                        duel->selectedAction, m->active, m->mode, m->choice, m->index,
                        m->count, m->closing, duel->players[0].lifePoints, duel->players[1].lifePoints);
                for (unsigned side = 0; side < 2; ++side)
                    for (unsigned j = 0; j < 5; ++j)
                        fprintf(stderr, " %u", duel->players[side].slots[j].card.id);
                for (unsigned j = 0; j < duel->players[0].handCount; ++j)
                    fprintf(stderr, " %u", duel->players[0].hand[j].id);
                fputc('\n', stderr);
            }
            if (gSave.system.chapter == 33 && (board == 1 || board % 100 == 0) &&
                getenv("GX_TEST_DECK")) {
                unsigned n = duel->players[1].deckCount;
                CHECK(n <= 80 && duel->players[1].handCount <= 80);
                fprintf(stderr, "opponent %d summon %u hand", tick, Duel_GetOpponentSummonFlagForThreeCards());
                for (unsigned i = 0; i < duel->players[1].handCount; ++i)
                    fprintf(stderr, " %u", duel->players[1].hand[i].id);
                if (board == 1) {
                    fputs(" deck", stderr);
                    for (unsigned i = 0; i < n; ++i)
                        fprintf(stderr, " %u", duel->players[1].deck[i].id);
                }
                fputc('\n', stderr);
            }
            if (getenv("GX_TEST_DECK") && (board == 1 || board % 100 == 0)) {
                unsigned count = duel->players[0].deckCount;
                CHECK(count <= 80 && duel->players[0].handCount <= 80);
                fprintf(stderr, "battle-deck %u %u", board, count);
                for (unsigned i = 0; i < count; i++)
                    fprintf(stderr, " %u", duel->players[0].deck[i].id);
                for (unsigned i = 0; i < duel->players[0].handCount; i++)
                    fprintf(stderr, " %u", duel->players[0].hand[i].id);
                fputc('\n', stderr);
            }
            if (boot || pad || board == 1 || board % 100 == 0 || finished)
                fprintf(stderr, "board %u tick %d pad %u turn %u side %d phase %d hand %u LP %d/%d request %d/%d\n",
                        board, tick, pad, (unsigned)duel->turnCount, duel->turnPlayer, duel->phase,
                        (unsigned)duel->players[0].handCount, duel->players[0].lifePoints,
                        duel->players[1].lifePoints, duel->requestActive, duel->requestKind);
            if (boot || pad || board % 100 == 0) {
                fprintf(stderr, "cards %u field %u/%u battle %u action %d hand", board,
                        duel->players[0].slots[2].card.id, duel->players[1].slots[2].card.id,
                        (unsigned)duel->battleStep, duel->selectedAction);
                for (unsigned j = 0; j < duel->players[0].handCount; ++j)
                    fprintf(stderr, " %u", duel->players[0].hand[j].id);
                fputc('\n', stderr);
                if (getenv("GX_TEST_DECK")) {
                    fprintf(stderr, "selection %d id %d area %u index %d action %d slot %d field",
                            tick, duel->selectedId, (unsigned)duel->selectedArea, duel->selectedIndex,
                            duel->selectedAction, duel->actionSlot);
                    for (unsigned j = 0; j < 11; ++j)
                        fprintf(stderr, " %u", duel->players[0].slots[j].card.id);
                    fputc('\n', stderr);
                }
            }
        }
        if (pc_handoff_due()) {
#ifdef CAMPAIGN_FIXTURE
            if (pending) {
                CHECK(gOv002_Duel.winner == 1 && gOv002_Duel.players[0].result == 1);
                pending = 0;
            }
#endif
            if (mode == 28 && getenv("GX_TEST_LESSONS"))
                fprintf(stderr, "puzzle %d result %d played %08x solved %08x\n", gSharedState.puzzle,
                        gSharedState.duelResult, gSave.puzzlesPlayed[0], gSave.puzzlesSolved[0]);
            if ((gSharedState.duelType == 1 || gSharedState.duelType == 2) &&
                getenv("GX_TEST_COMMANDS")) {
                u32 scores[3];
                memcpy(scores, &gSharedState.gameNumber, sizeof scores);
                fprintf(stderr, "match %d index %u scores %u %u result %d next %d\n",
                        tick, scores[0], scores[1], scores[2], gSharedState.duelResult,
                        gSharedState.firstPlayer);
            }
            CHECK(pc_resume_campaign());
            fprintf(stderr, "campaign %d mode %d\n", tick, pc_scene_mode());
            if (getenv("GX_TEST_COMMANDS"))
                fprintf(stderr, "earned %d level %u exp %u points %u\n",
                        tick, gSave.level, gSave.experience, gSave.points);
        }
        if (mode == 42 && pc_scene_mode() != mode)
            fprintf(stderr, "creation %d %.20s %08x\n", tick, gSave.name, (unsigned)gSave.looks);
#ifdef PLAN_INPUTS
        /* Separate input discovery tool. Always replay in title-run with video. */
        CHECK(!frames);
        if (pc_result_ready()) {
            size_t bad = 0;
            CHECK(pc_present_duel(&main_screen, &sub, &bad));
        }
#else
        if (frames)
            CHECK(emit_display(frames));
        size_t bad = 0;
        CHECK(pc_present_duel(&main_screen, &sub, &bad));
#endif
#ifdef GX_ALSA
        if (output) { CHECK(pc_output_pump()); } else
#endif
        pc_audio_silent_tick();
        CHECK(pc_finish_tick());
    }
    if (getenv("GX_TEST_LESSONS") && Save_Exists())
        fprintf(stderr, "progress played %08x/%08x solved %08x/%08x read %08x\n",
                gSave.puzzlesPlayed[0], gSave.puzzlesPlayed[1], gSave.puzzlesSolved[0],
                gSave.puzzlesSolved[1], gSave.tutorialRead[0]);
    if (Save_Exists())
        fprintf(stderr, "backup name %.20s looks %08x chapter %u/%u points %u\n",
                gSave.name, (unsigned)gSave.looks, gSave.system.chapter, gSave.system.part, gSave.points);
#ifdef GX_LCD_HASH
    if (frames == stdout)
        CHECK(test_hash_display(NULL));
#endif
    CHECK(!frames || !fclose(frames));
    CHECK(!pc_audio_errors());
#ifdef GX_ALSA
    if (output) pc_output_close();
#endif
    CHECK(pc_end_duel());
    pc_effect_detach();
    CHECK(pc_backup_close());
    return 0;
}
