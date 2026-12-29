#include "story_scene.h"
#include "script_lifecycle.h"
#include "geometry_buffer.h"
#include "janken/entry.h"
#include "game/ov011_core.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "save/game_save.h"
extern void SysWork_ClearField0x810(void);

extern int gRandSeed;
extern void SysWork_AddShipAndRarePoints(int score);
extern int pc_credits_resources(void);
extern void PlayerTitle_Unlock(int), SysWork_SetGameCleared(unsigned), Mail_SendSpecial(int);
extern void Duelist_SetPosition(int, int, int), SysWork_SetArea(int);
extern int Scene_LeaveMapOrRoom(void);
extern int Scene_LeaveAcademy(void);
extern int Duelist_ChooseDeck(int, int);
_Static_assert(offsetof(Save, namedDeck.language) + 292 == PC_MAP_ENTRY_SIZE - 56,
               "EUR save through the active deck");
_Static_assert(offsetof(MapRandom, increment) == 16, "two 64-bit RNG words");

extern const int gDeckChapterTierThresholds[8];
/* EUR mode is an integer index. Only the callback resolved from it is
 * a host pointer. Stack records live in Save and contain no addresses. */
typedef struct {
    int mode, result, choice, extra;
} SceneRecord;
typedef struct {
    SceneRecord entries[8];
    unsigned count;
} PcSceneStack;
enum { MODE = 0xb64, STACK = 0x9b8, EVENT = 0x81c };
_Static_assert(sizeof(PcSceneStack) == 132 && STACK + sizeof(PcSceneStack) == 0xa3c,
               "EUR return stack");
_Static_assert(offsetof(SharedState, step) == MODE + 8 &&
               offsetof(SharedState, result) == 0x3c, "EUR scene result and mode");

static unsigned char *stack_bytes(void) { return (unsigned char *)&gSave + STACK; }
static int read_int(const void *src) {
    int n;
    memcpy(&n, src, sizeof n);
    return n;
}
int pc_scene_mode(void) { return read_int((const char *)&gSharedState + MODE); }
static void set_mode(int mode) { memcpy((char *)&gSharedState + MODE, &mode, sizeof mode); }

/* GXM1 captures a private EUR scene boundary. The stale ARM script
 * address has no owner after the previous scene has finished. */
int pc_read_map_entry(const unsigned char *p, size_t length) {
    int full = length == 56 + PC_SAVE_BYTES && !memcmp(p, "GXM2", 4);
    if (!full && (length != PC_MAP_ENTRY_SIZE || memcmp(p, "GXM1", 4)))
        return 0;
    const unsigned char *save = p + 56;
    if (!(save[4] & 7) || (save[4] & 7) > 5 || !(save[0x8dc] & 15) || (save[0x8dc] & 15) > AREAS ||
        (unsigned)read_int(save + STACK + 128) >= 8 ||
        (unsigned)read_int(save + 0x928) >= (unsigned)gDeckChapterTierThresholds[7] ||
        !memchr(save + 0xa3d, 0, sizeof gSave.name) || (unsigned)read_int(p + 28) > 95)
        return 0;
    gSharedState = (SharedState){0};
    unsigned char image[PC_SAVE_BYTES] = {0};
    memcpy(image, save, length - 56);
    pc_restore_snapshot(image);
    SCRIPT_WORK()->scriptRef = 0;
    memcpy((char *)&gSharedState + offsetof(SharedState, extraFrames), p + 4, 28);
    gRandSeed = read_int(p + 32);
    gRandom = (MapRandom){0};
    memcpy(&gRandom, p + 36, 20);
    set_mode(4);
    Scene_SetFunction(Ov011_RunMapScene);
    return 1;
}

static void record_scene(int push) {
    PcSceneStack stack;
    memcpy(&stack, stack_bytes(), sizeof stack);
    if (stack.count >= 8) {
        fputs("Scene stack full\n", stderr);
        abort();
    }
    stack.entries[stack.count] = (SceneRecord){pc_scene_mode(), gSharedState.result,
        gSharedState.choice, read_int(&gSharedState.unk044)};
    stack.count += push;
    memcpy(stack_bytes(), &stack, sizeof stack);
}
void Scene_RecordCurrent(void) { record_scene(0); }
void Scene_Push(void) { record_scene(1); }
int Scene_Pop(void) {
    PcSceneStack stack;
    memcpy(&stack, stack_bytes(), sizeof stack);
    if (!stack.count)
        return -1;
    if (stack.count > 8)
        abort();
    SceneRecord prior = stack.entries[--stack.count];
    gSharedState.result = prior.result;
    gSharedState.choice = prior.choice;
    memcpy(&gSharedState.unk044, &prior.extra, sizeof prior.extra);
    memcpy(stack_bytes(), &stack, sizeof stack);
    return prior.mode;
}

/* Scene_ResumeSaved reads the previous record's arguments and the next
 * record's mode. The normal main dispatcher increments the mode later. */
int Scene_ResumeSaved(void) {
    PcSceneStack stack;
    memcpy(&stack, stack_bytes(), sizeof stack);
    if (!stack.count || stack.count >= 8)
        return 0;
    SceneRecord prior = stack.entries[stack.count - 1];
    gSharedState.result = prior.result;
    gSharedState.choice = prior.choice;
    memcpy(&gSharedState.unk044, &prior.extra, sizeof prior.extra);
    int mode = stack.entries[stack.count].mode;
    while (mode == 22 || mode == 54 || mode == 46 || mode == 56 || mode == 38) {
        mode = Scene_Pop();
        gSharedState.result = gSharedState.choice = 0;
    }
    if (mode < 0 || mode > 255)
        return 0;
    set_mode(mode - 1);
    return mode >= 4;
}
int pc_start_credits(void) {
    if (!pc_credits_resources()) {
        fputs("Credits require EUR overlay 21 and GXS6 resources\n",stderr);
        return 0;
    }
    pc_geometry_begin();
    Scene_SetFunction(Ov021_RunCreditsScene);
    return 1;
}


/* These three script owners can launch a solo duel. Use the same lookup
 * to install a popped scene and to check the resulting host callback. */
static SceneStep campaign_scene(int mode) {
    switch (mode) {
    case 4: return Ov011_RunMapScene;
    case 6: return Ov012_RunRoomScene;
    case 8: return Ov013_RunAcademyScene;
    default: return NULL;
    }
}

int pc_is_campaign_scene(void) {
    SceneStep expected = campaign_scene(pc_scene_mode());
    return expected && pc_current_scene() == expected;
}

/* The main dispatcher owns mode lookup. Refuse unmigrated callbacks. */
static int dispatch_mode(void) {
    int mode = pc_scene_mode();
    /* EUR gSceneModeTargets[4] selects entry 14 of gSceneTable.
     * Scene_Run's case 4 exits through pc_finish_map_exit. */
    SceneStep scene = campaign_scene(mode);
    if (scene) {
        Scene_SetFunction(scene);
        return 0;
    }
    if (mode == 10 || mode == 12 || mode == 16 || mode == 18 || mode == 20) {
        if (!duel_script_header(PC_CARD_LIST)) {
            fputs("Card menus require EUR GXS4 resources (script_pack.py --cards)\n", stderr);
            return -1;
        }
        pc_geometry_begin();
        if (mode == 10) {
            pc_reset_deck_editor();
            Scene_SetFunction(Ov006_RunDeckEditScene);
        } else if (mode == 12) {
            pc_reset_deck_tune();
            Scene_SetFunction(Ov006_RunDeckTuneScene);
        } else if (mode == 16) {
            pc_reset_recipe_view();
            Scene_SetFunction(Ov006_RunRecipeViewScene);
        } else if (mode == 18) {
            pc_reset_limit_list();
            Scene_SetFunction(Ov006_RunLimitListScene);
        } else {
            pc_reset_card_list();
            Scene_SetFunction(Ov006_RunCardListScene);
        }
        return 0;
    }
    if (mode == 24) {
        if (!duel_script_header(PC_SHOP_BACKGROUND)) {
            fprintf(stderr, "Pack shop requires EUR GXS3 resources (script_pack.py --shop)\n");
            return -1;
        }
        pc_geometry_begin();
        Scene_SetFunction(Ov008_RunPackShopScene);
        return 0;
    }
    if (mode == 26 || mode == 28) {
        Scene_SetFunction(mode == 26 ? Ov010_RunTutorialScene : Ov010_RunPuzzleScene);
        return 0;
    }
    if (mode == 32) {
        if (!pc_password_resources()) {
            fputs("Password scene requires EUR overlay 9 and GXS5 resources\n", stderr);
            return -1;
        }
        pc_geometry_begin();
        Scene_SetFunction(Ov009_RunPasswordScene);
        return 0;
    }
    if (mode == 34) return pc_start_credits() ? 0 : -1;
    if (mode == 36) {
        Scene_SetFunction(Ov022_RunGameOverScene);
        return 0;
    }
    if (mode == 38) {
        pc_geometry_begin();
        pc_reset_clear_save();
        Scene_SetFunction(Ov006_RunClearSaveScene);
        return 0;
    }
    if (mode == 44) {
        Scene_SetFunction(Ov020_RunQuizScene);
        return 0;
    }
    if (mode == 48) {
        pc_reset_closet();
        Scene_SetFunction(Ov017_RunClosetScene);
        return 0;
    }
    if (mode == 50) {
        pc_reset_duelist_list();
        Scene_SetFunction(Ov019_RunDuelistListScene);
        return 0;
    }
    if (mode == 30) {
        Scene_SetFunction(Ov015_RunMailScene);
        return 0;
    }
    if (mode == 42) {
        pc_init_creation();
        Scene_SetFunction(Ov014_RunCharaMakeScene);
        return 0;
    }
    if (mode != 52) {
        fprintf(stderr, "Native scene %d unavailable\n", mode);
        return -1;
    }
    Scene_SetFunction(Duel_RunScene);
    return 0;
}

/* Scene_Run case 42 pops the caller and compensates for the subsequent
 * dispatcher increment. Scene_Pop also restores its result and choice. */
int pc_finish_creation(void) {
    if (pc_scene_mode() != 42)
        return 0;
    int mode = Scene_Pop();
    if (mode < 0)
        return 0;
    set_mode(mode);
    return dispatch_mode() == 0;
}

static int valid_campaign(void) {
    const unsigned char *save = (const unsigned char *)&gSave;
    return gSave.language && gSave.language <= 5 && (save[0x8dc] & 15) &&
           (save[0x8dc] & 15) <= AREAS && (unsigned)read_int(save + STACK + 128) < 8 &&
           (unsigned)gSave.system.chapter < (unsigned)gDeckChapterTierThresholds[7] &&
           memchr(gSave.name, 0, sizeof gSave.name);
}

/* The Continue and Erase choices both operate on a private, exclusive
 * copy. Never open the source device for writing, even on a failed read. */
int pc_copy_campaign(const char *source, const char *target) {
    if (!source || !target || !pc_backup_open_readonly(source))
        return 0;
    unsigned char *image = malloc(PC_BACKUP_SIZE);
    int ok = image && pc_backup_read(0, image, PC_BACKUP_SIZE);
    if (!pc_backup_close() || !ok || !pc_backup_create(target)) {
        free(image);
        return 0;
    }
    ok = pc_backup_write(0, image, PC_BACKUP_SIZE) && pc_backup_flush();
    free(image);
    if (!ok || !Save_CheckBackup() || !Save_Exists() || !Save_Read() || !valid_campaign()) {
        pc_backup_close();
        return 0;
    }
    return 1;
}

/* Continue branch of Scene_LeaveTitle and Scene_Run. This private
 * test entry starts after the title choice, with a read-only device.
 * Limit it to the two scene types whose lifecycle the host owns. */
int pc_continue_test(const char *file) {
    if (!pc_backup_open_readonly(file))
        return 0;
    int loaded = Save_CheckBackup() && Save_Exists() && Save_Read();
    if (!pc_backup_close() || !loaded)
        return 0;
    if (!valid_campaign())
        return 0;
    SysWork_ClearField0x810();
    if (!Scene_ResumeSaved())
        set_mode(5);
    int prior = pc_scene_mode();
    if (prior != 3 && prior != 5)
        return 0;
    gRandom = (MapRandom){gSharedState.frame, 0x5d588b656c078965ULL, 0x269ec3};
    gSharedState.result = gSharedState.choice = 0;
    memset(&gSharedState.unk044, 0, sizeof gSharedState.unk044);
    gSharedState.goalDuelist = 0;
    set_mode(prior + 1);
    return dispatch_mode() == 0;
}

/* EUR 02000ef8. The PC scene function is the resolved callback,
 * not the packed ARM address from the request table. */
int Scene_ReturnToPrevious(void) {
    switch (pc_scene_mode()) {
    case 0x16: case 0x1c: case 0x20: case 0x34: case 0x36:
        set_mode(Scene_Pop());
        if (dispatch_mode() != 0)
            abort();
        memset((unsigned char *)&gSharedState + MODE + sizeof(int), 0, sizeof(int));
        return 1;
    default:
        return 0;
    }
}
void Scene_Reset(void) {
    memset(stack_bytes() + offsetof(PcSceneStack, count), 0, sizeof(unsigned));
    set_mode(0);
    Scene_SetFunction(pc_request_first_scene);
}

/* Alternate story setup (EUR 020125ac), both players under CPU control. */
void Duel_SetUpFixedOpponent(int unused) {
    (void)unused;
    gSharedState.duelStep = 0;
    gSharedState.unkbbc[0] = 1;
    gSharedState.unkbbc[1] = 0x26;
    gSharedState.unkbc4[0] = -1;
    gSharedState.unkbc4[1] = Duelist_ChooseDeck(0x26, 0);
    gSharedState.timedDuel = 0;
    gSharedState.timeLimit = -1;
    gSharedState.random = 0;
    gSharedState.player = 0;
    gSharedState.firstPlayer = 2;
    gSharedState.controls[0] = gSharedState.controls[1] = 1;
    gSharedState.duelType = 0;
    gSharedState.unkb84 = 1;
}

/* GXS1 contains the last map display, before Scene_LeaveMapOrRoom.
 * No selected deck, first player, duel seed or destination mode. */
int pc_read_map_exit(const unsigned char *bytes, size_t length) {
    if (length != 544 || memcmp(bytes, "GXS1", 4) || read_int(bytes + 20) != 4 ||
        read_int(bytes + 40) != 1 || read_int(bytes + 204) < 0 || read_int(bytes + 204) >= 8 ||
        !bytes[56] || bytes[56] > 95 || (bytes[66] & 31) ||
        (unsigned)read_int(bytes + 68) >= (unsigned)gDeckChapterTierThresholds[7] ||
        !memchr(bytes + 209, 0, sizeof gSave.name))
        return 0;
    gSharedState = (SharedState){0};
    gSave = (Save){0};
    memcpy((char *)&gSharedState + offsetof(SharedState, frame), bytes + 4, 16);
    set_mode(read_int(bytes + 20));
    gRandSeed = read_int(bytes + 24);
    memcpy(&gSave, bytes + 28, 8);
    memcpy(SysWork_GetStoryEvent(), bytes + 36, 32);
    memcpy((char *)&gSave + offsetof(Save, system.chapter), bytes + 68, 8);
    memcpy(stack_bytes(), bytes + 76, sizeof(PcSceneStack));
    memcpy((char *)&gSave + offsetof(Save, name) - 1, bytes + 208, 44);
    memcpy((char *)&gSave + offsetof(Save, namedDeck.language), bytes + 252, 292);
    return 1;
}

/* Story handlers run before the menu return. */
int pc_finish_map_exit(void) {
    int mode = pc_scene_mode();
    if (mode == 8) {
        if (Scene_LeaveAcademy())
            set_mode(Scene_Pop() - 1);
    } else if (mode == 10 || mode == 12 || mode == 16 || mode == 18 || mode == 20 || mode == 24) {
        pc_geometry_release();
        set_mode(Scene_Pop() - 1);
    } else if (mode == 34) {
        /* EUR Scene_Run case 34 records completion only after the roll. */
        pc_geometry_release();
        PlayerTitle_Unlock(0x21);
        SysWork_SetGameCleared(1);
        Mail_SendSpecial(7);
        Mail_SendSpecial(10);
        for (int i = 0; i < 2; ++i) {
            int previous = Scene_Pop();
            if (previous < 0) return 0;
            set_mode(previous - 1);
        }
        Duelist_SetPosition(0, 0xd8000, 0xe4000);
        SysWork_SetArea(2);
        Scene_Push();
        set_mode(0x25);
    } else if (mode == 36 || mode == 38) {
        if (mode == 38) pc_geometry_release();
        Scene_Reset();
        /* EUR Scene_Run still calls Scene_StartNext after cases 36 and 38.
         * Only a cold boot waits for the initial mode-zero callback. */
        return pc_advance_boot();
    } else if (mode == 44) {
        /* Scene_Run case 44 updates both counters before restoring the caller. */
        SysWork_AddShipAndRarePoints(gSharedState.result);
        set_mode(Scene_Pop() - 1);
    } else if (mode == 26 || mode == 30 || mode == 48 || mode == 50) {
        set_mode(Scene_Pop() - 1);
    } else if (mode == 4 || mode == 6) {
        Scene_LeaveMapOrRoom();
    } else {
        return 0;
    }
    set_mode(pc_scene_mode() + 1);
    return dispatch_mode() == 0;
}

extern void Scene_LeaveTitle(void);
/* Scene_Reset starts Scene_Run with no active handler. Its first call
 * resolves gSceneModeTargets[0], a direct function rather than an overlay. */
int pc_request_first_scene(void) {
    Scene_SetFunction(Scene_ReturnOne);
    return 0;
}

static int start_frontend(int boot) {
    if (!Save_CheckBackup())
        return 0;
    gSharedState.version = 2;
    if (!Save_ResetData())
        return 0;
    set_mode(boot ? 0 : 2);
    Scene_SetFunction(boot ? pc_request_first_scene : Ov018_RunTitleScene);
    return 1;
}

int pc_start_title(void) { return start_frontend(0); }
int pc_start_boot(void) { return start_frontend(1); }

/* Scene_StartNext dispatches the initial callback, logos and title in order.
 * Only the scene itself decides when the step sequence is complete. */
int pc_advance_boot(void) {
    int mode = pc_scene_mode();
    if (mode != 0 && mode != 1)
        return 0;
    set_mode(mode + 1);
    Scene_SetFunction(mode == 0 ? Ov001_RunLogoScene : Ov018_RunTitleScene);
    return 1;
}

int pc_finish_title(void) {
    if (gSharedState.result == 1 && !valid_campaign())
        return 0;
    Scene_LeaveTitle();
    int prior = pc_scene_mode();
    if (prior != 3 && prior != 5)
        return 0;
    gRandom = (MapRandom){gSharedState.frame, 0x5d588b656c078965ULL, 0x269ec3};
    gSharedState.result = gSharedState.choice = 0;
    memset(&gSharedState.unk044, 0, sizeof gSharedState.unk044);
    gSharedState.goalDuelist = 0;
    set_mode(prior + 1);
    return dispatch_mode() == 0;
}
