#include "entry.h"
#include "game/ov003_core.h"
#include "deck_catalog.h"
#include "duel_scene.h"
#include "story_scene.h"
#include "resources.h"
#include "duel_exit.h"
#include <string.h>
#include <stdio.h>

static SceneStep current_scene;
void Scene_SetFunction(SceneStep step) {
    current_scene = step;
    gSharedState.step = gSharedState.part = 0;
    gSharedState.unkb74 = gSharedState.unkb78 = 0;
}
SceneStep pc_current_scene(void) { return current_scene; }
void Memory_FreeGroups(void) {
    for (unsigned i = 0; i < 3; ++i)
        duel_release_group(i);
}

typedef struct {
    u8 language;
    char name[26];
    u8 reserved;
    PcDuelDeck cards;
} SavedDeck;
_Static_assert(sizeof(SavedDeck) == 292 && offsetof(Save, namedDeck.language) == 0xb00,
               "EUR saved deck");
_Static_assert(offsetof(SharedState, nameLanguages) - offsetof(SharedState, unkb84) == 72 &&
               offsetof(Save, looks) - offsetof(Save, name) == 39, "request data ranges");

int pc_read_duel_request(const unsigned char *bytes, size_t length) {
    if (length != 452 || memcmp(bytes, "GXJ1", 4))
        return 0;
    const u8 *p = bytes + 4;
    SharedState state = {0};
    Save save = {0};
    memcpy(&state.frame, p, 4);
    memcpy((u8 *)&state + offsetof(SharedState, unkb84), p + 4, 72);
    memcpy((u8 *)&state + offsetof(SharedState, random), p + 76, 20);
    memcpy(&save, p + 96, 8);
    memcpy(&save.system.chapter, p + 104, 8);
    memcpy((u8 *)&save + offsetof(Save, name) - 1, p + 112, 44);
    memcpy((u8 *)&save + offsetof(Save, namedDeck.language), p + 156, sizeof(SavedDeck));
    if (state.player || state.duelType || state.duelStep || state.controls[0] != CONTROL_PLAYER ||
        state.controls[1] != CONTROL_COMPUTER || state.firstPlayer != FIRST_PLAYER_WINNER ||
        state.unkbbc[0] || state.unkbbc[1] <= 0 || state.unkbbc[1] > 95 || state.unkbc4[0] ||
        state.unkbc4[1] <= 0 || state.unkbc4[1] >= Deck_GetCount() ||
        !memchr(save.name, 0, sizeof save.name))
        return 0;
    gSharedState = state;
    gSave = save;
    Scene_SetFunction(Duel_RunScene);
    return 1;
}

extern void pc_janken_card_work(void);
/* EUR Duel_RunScene selects each deck independently. A negative selector
 * preserves the deck and name just installed by the tuning scene. */
static int prepare_deck(PcDuelDeck *cards, int side) {
    int id = gSharedState.unkbc4[side];
    char *name = gSharedState.deckNames[side];
    if (id == 0) {
        SavedDeck saved;
        memcpy(&saved, (const u8 *)&gSave + offsetof(Save, namedDeck.language), sizeof saved);
        if (!memchr(saved.name, 0, sizeof saved.name))
            return 0;
        gSharedState.deckNameLanguages[side] = saved.language;
        strcpy(name, saved.name);
        *cards = saved.cards;
        gSharedState.opponentLevel = gSave.level;
    } else if (id > 0) {
        if (!pc_load_catalog_deck(id, cards, name))
            return 0;
        gSharedState.opponentLevel = Deck_GetLevel(id);
        gSharedState.deckNameLanguages[side] = gSave.language;
    }
    return memchr(name, 0, sizeof gSharedState.deckNames[side]) &&
           cards->deckCount && cards->deckCount <= 80 &&
           cards->extraCount <= 30 && cards->sideCount <= 15;
}

static int prepare_local(void) {
    PcDuelSetup setup = {0};
    memcpy(&setup, (const u8 *)&gSharedState + offsetof(SharedState, random), sizeof setup);
    pc_janken_card_work();
    CardData_Load(0);
    for (int side = 0; side < 2; ++side) {
        if (!prepare_deck(&setup.decks[side], side)) {
            CardData_Free();
            return 0;
        }
        int person = gSharedState.unkbbc[side];
        const char *name = person ? GameText_Get(person + 0x578) : gSave.name;
        char *dst = gSharedState.names[side];
        if (strlen(name) > 24) {
            memcpy(dst, name, 22);
            memcpy(dst + 22, "..", 3);
        } else {
            strcpy(dst, name);
        }
        gSharedState.nameLanguages[side] = person ? gSave.language : gSave.nameLanguage;
    }
    if (!setup.seed)
        setup.seed = (u16)gSharedState.frame;
    memcpy((u8 *)&gSharedState + offsetof(SharedState, random), &setup, sizeof setup);
    CardData_Free();
    return 1;
}

/* EUR Duel_RunScene. A puzzle already describes both sides in its YDQ
 * resource. Only ordinary duels prepare decks and consume player RNG. */
int Duel_RunScene(void) {
    int puzzle = pc_academy_puzzle();
    if (Link_GetKind() || (gSharedState.duelType && !puzzle && !pc_local_match()))
        return -1;
    if (!gSharedState.duelStep) {
        if (!puzzle && !prepare_local())
            return -1;
        gSharedState.gameNumber = 0;
        gSharedState.gamesWon[1] = 0;
        gSharedState.gamesWon[0] = 0;
        memset(&gSharedState.unkbb8, 0, sizeof gSharedState.unkbb8);
        gSharedState.duelResult = 0;
        ++gSharedState.duelStep;
    }
    if (gSharedState.duelStep == 1) {
        ++gSharedState.duelStep;
        if (gSharedState.firstPlayer >= FIRST_PLAYER_WINNER) {
            gOv003_SceneState = (JankenData){0};
            gOv003_Janken = (Janken){0};
            Scene_SetFunction(Ov003_RunJankenScene);
            return 0;
        }
    }
    if (gSharedState.duelStep == 2) {
        SceneStep next = pc_request_duel_overlay();
        if (!next)
            return -1;
        Scene_SetFunction(next);
        return 0;
    }
    if (puzzle && gSharedState.duelStep == 3 && pc_result_ready() &&
        gSharedState.duelResult >= 1 && gSharedState.duelResult <= 3) {
        gSharedState.duelStep = 0;
        Scene_SetFunction(Ov010_RunPuzzleScene);
        return 0;
    }
    if (gSharedState.duelStep == 3 && pc_commit_duel_result()) {
        if (gSharedState.duelStep == 4)
            return 0;
        return Scene_ReturnToPrevious() ? 0 : 1;
    }
    if (pc_local_match() && gSharedState.duelStep == 4) {
        pc_reset_side_exchange();
        Scene_SetFunction(Ov006_RunSideExchangeScene);
        gSharedState.duelStep = 5;
        return 0;
    }
    if (pc_local_match() && gSharedState.duelStep == 5) {
        gSharedState.duelStep = 1;
        return 0;
    }
    return -1;
}
