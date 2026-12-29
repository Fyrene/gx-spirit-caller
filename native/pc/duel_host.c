#include "duel_host.h"
#include "story_scene.h"
#include "save/backup.h"
#include "duel_scene.h"
#include "deck_catalog.h"
#include "janken/entry.h"
#include "game/ov003_core.h"
#include <stdlib.h>
#include "game/scene2d.h"
#include "card.h"
#include "card_genre.h"
#include "resources.h"
#include "duel_video.h"
#include "controls.h"
#include "script_lifecycle.h"
#include "script_request.h"
#include "texture_queue.h"
#include <stdio.h>
#include <string.h>
#include "duel_exit.h"
extern unsigned char host_vram[], host_tex_palette[], host_io[8192];
static SceneStep overlay_step;
static int campaign_loaded;

/* Only the private RPS snapshot uses this partial legacy layout. */
int pc_read_handoff(const char *path) {
    unsigned char data[560];
    FILE *f = fopen(path, "rb");
    if (!f)
        return 0;
    uint32_t metadata[8];
    size_t count = fread(data, 1, sizeof data, f);
    if (count == sizeof data && (!memcmp(data, "GXM1", 4) || !memcmp(data, "GXM2", 4))) {
        unsigned char entry[56 + PC_SAVE_BYTES];
        size_t length = data[3] == '2' ? sizeof entry : PC_MAP_ENTRY_SIZE;
        memcpy(entry, data, count);
        int ok = fread(entry + count, 1, length - count, f) == length - count &&
                 fgetc(f) == EOF && !ferror(f);
        return !fclose(f) && ok && pc_read_map_entry(entry, length);
    }
    if (count == 544 && !memcmp(data, "GXS1", 4)) {
        int ok = !ferror(f) && feof(f);
        return !fclose(f) && ok && pc_read_map_exit(data, count);
    }
    if (count == 452 && !memcmp(data, "GXJ1", 4)) {
        int ok = !ferror(f) && feof(f);
        return !fclose(f) && ok && pc_read_duel_request(data, count);
    }
    int compact = count == 328 && !memcmp(data, "GXH2", 4);
    size_t extra;
    if (compact) {
        memcpy(metadata, data, sizeof metadata);
        extra = sizeof metadata;
        /* Only the human deck is stored. Restore the result and language
         * words after the gap left for the ROM deck. */
        memcpy(data + 548, data + 316, 12);
        memmove(data, data + 32, 284);
        memset(data + 284, 0, 264);
    } else
        extra = fread(metadata, 1, sizeof metadata, f);
    int valid = (compact || (count == sizeof data &&
                 (!extra || (extra == sizeof metadata && !memcmp(metadata, "GXH1", 4))))) &&
                fgetc(f) == EOF && !ferror(f);
    if (fclose(f) || !valid)
        return 0;
    memcpy((unsigned char *)&gSharedState + offsetof(SharedState, random), data, 556);
    /* Both snapshot formats start at the return from overlay 3. */
    gSharedState.duelStep = 2;
    memcpy((unsigned char *)&gSave + 4, data + 556, 4);
    if (extra) {
        gSharedState.unkb84 = metadata[1];
        gSave.looks = metadata[2];
        memcpy(gSharedState.unkbbc, metadata + 3, sizeof gSharedState.unkbbc);
        memcpy(gSharedState.unkbc4, metadata + 5, sizeof gSharedState.unkbc4);
        if (metadata[7] != UINT32_MAX)
            gSharedState.opponentLevel = (int)metadata[7];
    } else {
        /* Compatibility with the original, unextended first-duel fixture. */
        fputs("Partial handoff. Missing portrait state, using the original first-duel field.\n",
              stderr);
        gSharedState.unkb84 = 21;
    }
    if (compact) {
        int id = gSharedState.unkbc4[1];
        PcDuelDeck opponent;
        if (gSharedState.player != 0 || gSharedState.controls[0] != 0 ||
            gSharedState.controls[1] != 1 || gSharedState.unkbc4[0] != 0 ||
            !pc_load_catalog_deck(id, &opponent, gSharedState.deckNames[1])) {
            fprintf(stderr, "Cannot load local opponent deck %d\n", id);
            return 0;
        }
        memcpy((unsigned char *)&gSharedState + offsetof(SharedState, random) +
                   offsetof(PcDuelSetup, decks[1]), &opponent, sizeof opponent);
        gSharedState.deckNameLanguages[1] = gSave.language;
        gSharedState.opponentLevel = Deck_GetLevel(id);
    }

    return (unsigned)gSharedState.firstPlayer < 2 && (unsigned)gSharedState.player < 2;
}
/* Boot uses one input sample per Main_RunLoop iteration. Direct scene
 * fixtures retain their original synchronous start and input numbering. */
static int clocked_boot, board_phase, loading_tick;
static int result_at_entry;
int pc_handoff_due(void) {
    return pc_result_ready() && (!clocked_boot || result_at_entry);
}
int pc_board_loading_tick(void) { return loading_tick; }

static int pc_board_init_step(void) {
    if (!board_phase) {
        const void *genre = func_02006c0c("bin/CARD_Genre.bin", 4, 0);
        if (!genre || !duel_mount_genre(genre, card_length(genre)))
            return 0;
        overlay_step = pc_current_scene();
        if (overlay_step != Ov002_RunDuelScene)
            return 0;
    }
    if (overlay_step() || gOv002_DuelScene.step != board_phase + 1 || !pc_finish_tick())
        return 0;
    if (++board_phase == 2) {
        Touch_Init();
        board_phase = 0;
        loading_tick = 0;
    }
    return 1;
}

static int pc_start_board(void) {
    if (!pc_finish_tick())
        return 0;
    loading_tick = 1;
    if (clocked_boot)
        return 1;
    return pc_board_init_step() && pc_board_init_step();
}
unsigned pc_duel_stage(void) { return gSharedState.duelStep; }
int pc_begin_duel(PcSoundDriver sound) {
    const void *audio = func_02006c0c("sound/ds_data_hed.sdat", 4, 0);
    if (!audio || !pc_sound_open(audio, card_length(audio), sound))
        return 0;
    pc_reset_vblank_clock();
    pc_reset_display();
    clocked_boot = pc_current_scene() == pc_request_first_scene;
    board_phase = loading_tick = 0;
    result_at_entry = 0;
    pc_reset_duel_scene();
    if ((pc_scene_mode() == 0 && pc_current_scene() == pc_request_first_scene) ||
        (pc_scene_mode() == 2 && pc_current_scene() == Ov018_RunTitleScene)) {
        campaign_loaded = 1;
        Touch_Init();
        return 1;
    }
    /* GXS1 can reconstruct the encounter, but lacks map state for a return. */
    campaign_loaded = (pc_scene_mode() == 4 && pc_current_scene() == Ov011_RunMapScene) ||
                      (pc_scene_mode() == 6 && pc_current_scene() == Ov012_RunRoomScene);
    if (campaign_loaded) {
        Touch_Init();
        return pc_finish_tick();
    }
    if (pc_scene_mode() == 4) {
        if (!pc_finish_tick() || !pc_finish_map_exit())
            return 0;
    } else
        Scene_SetFunction(Duel_RunScene);
    overlay_step = NULL;
    /* GXJ1 is captured when scene 52 is requested. Main_RunLoop still
     * completes the issuing frame before dispatching the new callback. */
    if (gSharedState.duelStep == 0)
        return pc_finish_tick();
    return Duel_RunScene() == 0 && pc_start_board();
}

/* Full boot returns control after cleanup. The outer loop has already
 * serviced that VBlank when Duel_RunScene is due on the next iteration.
 * Legacy direct entry consumes both callbacks in one controller sample. */
int pc_resume_campaign(void) {
    int puzzle = pc_academy_puzzle();
    if (!pc_handoff_due() || !campaign_loaded || (!puzzle && pc_scene_mode() != 52))
        return 0;
    if (!clocked_boot && !pc_finish_tick())
        abort();
    Scene_SetFunction(Duel_RunScene);
    /* Scene_ReturnToPrevious chooses the script owner from the scene stack.
     * Puzzle mode uses a separate continuation without popping it. */
    if (pc_current_scene()() != 0)
        abort();
    int between = pc_local_match() && gSharedState.duelStep == 4 &&
                  pc_current_scene() == Duel_RunScene;
    if (!between && (puzzle ? pc_current_scene() != Ov010_RunPuzzleScene : !pc_is_campaign_scene()))
        abort();
    overlay_step = NULL;
    pc_reset_duel_scene();
    return 1;
}
int pc_duel_step(unsigned buttons, int touched, int x, int y) {
    pc_sample_controls(buttons, touched, x, y);
    if (loading_tick) {
        if (!pc_board_init_step())
            abort();
        return 0;
    }
    result_at_entry = pc_result_ready();
    if (result_at_entry)
        return 1;
    if (!overlay_step) {
        SceneStep current = pc_current_scene();
        if (current == pc_request_first_scene || current == Scene_ReturnOne ||
            current == Ov001_RunLogoScene) {
            if (current() && !pc_advance_boot())
                abort();
            return 0;
        }
        if (current == Ov018_RunTitleScene) {
            if (current() && !pc_finish_title()) {
                fputs("Unsupported title exit\n", stderr);
                abort();
            }
            return 0;
        }
        if (current == Ov014_RunCharaMakeScene) {
            if (current() && !pc_finish_creation()) {
                fputs("Unsupported character creation return\n", stderr);
                abort();
            }
            return 0;
        }
        if (current == Ov011_RunMapScene || current == Ov012_RunRoomScene ||
            current == Ov009_RunPasswordScene ||
            current == Ov020_RunQuizScene ||
            current == Ov022_RunGameOverScene ||
            current == Ov021_RunCreditsScene || current == Ov006_RunClearSaveScene ||
            current == Ov013_RunAcademyScene || current == Ov008_RunPackShopScene ||
            current == Ov006_RunDeckEditScene ||
            current == Ov006_RunDeckTuneScene ||
            current == Ov006_RunCardListScene ||
            current == Ov006_RunRecipeViewScene || current == Ov006_RunLimitListScene ||
            current == Ov010_RunTutorialScene || current == Ov010_RunPuzzleScene ||
            current == Ov017_RunClosetScene ||
            current == Ov019_RunDuelistListScene ||
            current == Ov015_RunMailScene) {
            if (current() && !pc_finish_map_exit()) {
                fprintf(stderr, "Unsupported map exit %d, choice %d\n",
                        gSharedState.result, gSharedState.choice);
                abort();
            }
            return 0;
        }
        if (!current || current() != 0) {
            fputs("Unsupported pre-duel scene transition\n", stderr);
            abort();
        }
        if (pc_current_scene() == Ov002_RunDuelScene && !pc_start_board())
            abort();
        return 0;
    }
    overlay_step();
    return gOv002_DuelScene.step == 3;
}
int pc_present_duel(PcSurface *main_screen, PcScreen *sub_screen, size_t *bad_word) {
    const PcGeometryFrame *frame = pc_geometry_front();
    PcTextureMemory memory = {host_vram, host_tex_palette, 0x40000, 65536};
    /* 0229ab6c disables the planes and releases geometry one tick before
     * Duel_RunScene takes back control. Scan both 2D engines as usual. */
    int released = pc_result_ready() && !frame && !(host_io[1] & 1);
    if (released || (!overlay_step && !(frame && (host_io[0] & 8))))
        memset(main_screen, 0, sizeof *main_screen);
    else if (!frame || !pc_render_geometry(main_screen, frame, memory, bad_word))
        return 0;
    if (!pc_scan_main(main_screen) || !pc_scan_sub(sub_screen))
        return 0;
    pc_queue_display(main_screen, sub_screen, host_io[0x305] & 128);
    return 1;
}
int pc_finish_tick(void) {
    pc_sound_update();
    LoadQueue_Run(1);
    pc_vblank();
    pc_finish_vblank_wait();
    pc_move_resident_textures();
    return pc_finish_transfers();
}

/* Main_RunLoop checks the scanline before starting each transfer. There
 * is no ARM scanline clock on PC. Stop admitting work at the observed
 * saturation point of a bulk upload window (two full 0x4000 chunks).
 * Smaller entries share that window. Never split a GX transfer here.
 * This models saturation only, not CPU stalls or missed display periods. */
int pc_finish_transfers(void) {
    enum { BulkWindowBytes = 2 * 0x4000 };
    unsigned bytes = 0;
    int n = 0;
    int finish = gSharedState.finishLoads;
    while ((finish || bytes < BulkWindowBytes) &&
           (pc_process_upload(&bytes) || Object3d_UploadAdjustedPalette() ||
            LoadQueue_Run(2) || (finish && LoadQueue_Run(1)))) {
        if (++n >= 512)
            return 0;
    }
    gSharedState.finishLoads = 0;
    return 1;
}
int pc_release_board(void) {
    VBlank_ClearCallback();
    int done = ScriptPlayer_Finish();
    Object3d_Finish();
    duel_mount_genre(NULL, 0);
    pc_geometry_release();
    pc_release_duel_tables();
    Text_FreeFonts();
    for (int group = 0; group < 3; group++)
        duel_release_group(group);
    return done;
}
int pc_end_duel(void) {
    /* The release routines require a fully initialized overlay. */
    while (loading_tick)
        if (!pc_board_init_step())
            return 0;
    int done;
    if (!overlay_step) {
        if (pc_current_scene() == Ov003_RunJankenScene && gOv003_SceneState.scene.step)
            Ov003_FinishJanken();
        done = 1;
        if (pc_current_scene() == Ov001_RunLogoScene && gSharedState.step > 0 && gSharedState.step < 4)
            Ov001_FinishLogos();
        if (pc_current_scene() == Ov018_RunTitleScene && gSharedState.step > 0 && gSharedState.step <= 5)
            pc_release_title();
        if (pc_current_scene() == Ov014_RunCharaMakeScene)
            pc_release_creation();
        if (pc_current_scene() == Ov011_RunMapScene && gSharedState.step >= 2 && gSharedState.step < 4)
            Ov011_FreeMap();
        if (pc_current_scene() == Ov012_RunRoomScene && gSharedState.step >= 2 && gSharedState.step < 4)
            Ov012_FreeRoom();
        if (pc_current_scene() == Ov013_RunAcademyScene && gSharedState.step >= 1 && gSharedState.step < 4)
            Ov013_FreeAcademy();
        if (pc_current_scene() == Ov015_RunMailScene && gSharedState.step >= 1 && gSharedState.step <= 5)
            Ov015_FinishMail();
        if (pc_current_scene() == Ov017_RunClosetScene)
            pc_close_closet();
        if (pc_current_scene() == Ov019_RunDuelistListScene)
            pc_close_duelist_list();
        if ((pc_current_scene() == Ov010_RunTutorialScene || pc_current_scene() == Ov010_RunPuzzleScene) &&
            gSharedState.step >= 1 && gSharedState.step <= 5)
            Ov010_FinishScene();
        if (pc_current_scene() == Ov009_RunPasswordScene)
            pc_discard_password();
        if (pc_current_scene() == Ov022_RunGameOverScene && gSharedState.step > 0 && gSharedState.step < 6)
            Ov022_FinishGameOver();
        if (pc_current_scene() == Ov020_RunQuizScene && gSharedState.step > 0 && gSharedState.step < 6)
            pc_discard_quiz();
        if (pc_current_scene() == Ov021_RunCreditsScene) {
            pc_discard_credits();
            pc_geometry_release();
        }
        if (pc_current_scene() == Ov006_RunClearSaveScene) {
            pc_discard_clear_save();
            pc_geometry_release();
        }
        if (pc_current_scene() == Ov006_RunDeckEditScene) {
            pc_discard_deck_editor();
            pc_geometry_release();
        }
        if (pc_current_scene() == Ov006_RunSideExchangeScene)
            pc_discard_side_exchange();
        if (pc_current_scene() == Ov006_RunDeckTuneScene) {
            pc_discard_deck_tune();
            pc_geometry_release();
        }
        if (pc_current_scene() == Ov006_RunRecipeViewScene) {
            pc_discard_recipe_view();
            pc_geometry_release();
        }
        if (pc_current_scene() == Ov006_RunLimitListScene) {
            pc_discard_limit_list();
            pc_geometry_release();
        }
        if (pc_current_scene() == Ov006_RunCardListScene) {
            pc_discard_card_list();
            pc_geometry_release();
        }
        if (pc_current_scene() == Ov008_RunPackShopScene)
            pc_geometry_release();
    } else if (pc_result_ready()) {
        Scene_SetFunction(Duel_RunScene);
        int result = pc_current_scene()();
        /* Closing a partial map-exit replay may select the parent callback.
         * Do not run that callback without the complete map snapshot. */
        done = result == 1 || (result == 0 && (pc_is_campaign_scene() ||
               (pc_local_match() && gSharedState.duelStep == 4 && pc_current_scene() == Duel_RunScene)));
    } else
        done = pc_release_board();
    pc_sound_close();
    return done;
}
