#include "game/ov020_core.h"
#include "card.h"
#include "resources.h"
#include "shop/catalog.h"
#include <stdio.h>
#include <string.h>
#include "quiz/storage.h"
#include "cell_oam.h"
#include "cell_set.h"
#include "effect_audio.h"
#include "controls.h"
#include "save/game_save.h"
#include "story_scene.h"
#include "janken/entry.h"
extern void SysWork_SetNextScene(int);
#define CHECK(x) do { if (!(x)) { fprintf(stderr,"quiz line %d, language %d\n",__LINE__,gSave.language); return 1; } } while (0)

int main(int argc, char **argv) {
    CHECK(argc == 2 && card_open_eur(argv[1]) && pc_quiz_paths());
    CHECK(pc_quiz_graphics());
    for (int i = 0; i < 6; ++i) CHECK(func_02006c0c(gOv020_BgFiles[i],4,0));
    for (int i = 0; i < 2; ++i) {
        PcSpriteData sequences = pc_sprite_sequences(pc_quiz_sets[i].nanr);
        CHECK(sequences.bytes >= 2);
        CHECK(sequences.data[0] == 1 && sequences.data[1] == 0);
        Task_InvokeLocked(sequences.file);
        PcSpriteData picture = pc_sprite_picture(pc_quiz_sets[i].ncgr);
        PcSpriteData palette = pc_sprite_colors(pc_quiz_sets[i].nclr);
        CHECK(picture.bytes == (i ? 896u : 15104u) && palette.bytes == 512);
        Task_InvokeLocked(picture.file);
        Task_InvokeLocked(palette.file);
    }
    PcCellParts parts;
    PcSpriteData lower = pc_sprite_cells(pc_quiz_sets[0].ncer);
    for (int i = 0; i < 10; ++i) CHECK(pc_cell_parts(lower,i,&parts));
    Task_InvokeLocked(lower.file);
    SpriteFiles upper = pc_quiz_sets[1];
    upper.nclr = upper.ncgr = NULL;
    AnimationBank *bank;
    CellBank *cells;
    CellAnimation *arrow;
    void *loaded[2];
    pc_load_cell_set(&bank,&cells,&arrow,1,0,0,ENGINE_SUB,&upper,0,0,loaded);
    for (int i = 0; i < 120; ++i) {
        NNS_G2dTickCellAnimation(arrow,4096);
        CHECK(pc_bank_cell(bank,arrow->cell,&parts));
    }
    SpriteSet_Free(bank,&arrow,loaded);
    CHECK(!arrow && !loaded[0] && !loaded[1]);
    DuelCardTables tables = {0};
    pc_bind_card_tables(&tables);
    for (int lang = 1; lang <= 5; ++lang) {
        gSave.language = lang;
        CardData_Load(lang);
        GameText_Load(lang);
        char path[64];
        Ov020_MakeQuizPath(path, QUIZ_FILE_INDEX);
        const int *raw = func_02006c0c(path,4,0);
        CHECK(raw && card_length(raw) >= 262 * 14 * sizeof(int));
        int *index;
        Ov020_LoadQuizIndex(&index);
        CHECK(index != raw && !memcmp(index,raw,262 * 14 * sizeof(int)));
        int texts = 0;
        for (int part = 0; part < 7; ++part) {
            Ov020_MakeQuizPath(path, QUIZ_FILE_TEXTS + part);
            signed char *data = func_02006c0c(path,4,0);
            CHECK(data);
            size_t size = card_length(data);
            for (int q = 1; q < 262; ++q) {
                const int *entry = index + q * 14 + part * 2;
                if (entry[1] <= 0) continue;
                CHECK(entry[0] >= 0 && (size_t)entry[0] + entry[1] <= size);
                signed char src[516] = {0};
                CHECK(entry[1] <= 512);
                memcpy(src, data + entry[0], entry[1]);
                int n = Ov020_ExpandNameCodes(NULL,src);
                /* Original callers clear the output before expanding. */
                char out[1024] = {0};
                CHECK(n >= 0 && n < (int)sizeof out);
                CHECK(Ov020_ExpandNameCodes(out,src) == n && strlen(out) == (size_t)n);
                ++texts;
            }
        }
        printf("quiz language %d: %d texts\n",lang,texts);
        CHECK(texts == (lang == 3 ? 1493 : 1494));
        duel_free(index);
        GameText_Free();
        CardData_Free();
    }
    void *sdat = func_02006c0c("sound/sound_data.sdat",4,0);
    CHECK(sdat && pc_effect_attach(sdat,card_length(sdat)));
    void *sounds = func_02006c0c("sound/ds_data_hed.sdat",4,0);
    CHECK(sounds && pc_sound_open(sounds,card_length(sounds),pc_effect_driver()));
    gSave.language = 1;
    /* Isolate the Academy exit with the story flag already set. */
    int academy = 8;
    memcpy((unsigned char *)&gSharedState + 0xb64,&academy,sizeof academy);
    gSharedState.result = 3;
    int previous = 0;
    for (int timeout = 0; timeout < 2; ++timeout) {
        SysWork_SetNextScene(9);
        CHECK(pc_finish_map_exit() && pc_scene_mode() == 44 && pc_current_scene() == Ov020_RunQuizScene);
        int frame, step = -1;
        for (frame = 0; frame < 15000; ++frame) {
            pc_sample_controls(!timeout && frame % 12 == 0 ? KEY_A : 0,0,0,0);
            if (step != gSharedState.step) {
                step = gSharedState.step;
                fprintf(stderr,"quiz step %d at %d\n",step,frame);
            }
            if (pc_current_scene()()) break;
        }
        CHECK(frame < 15000 && step == 6);
        int seen = 0, solved = 0;
        for (int i = 0; i < 10; ++i) {
            seen += __builtin_popcount(pc_quiz_history.questionsSeen[i]);
            solved += __builtin_popcount(pc_quiz_history.questionsSolved[i]);
        }
        printf("quiz seen %d, solved %d, score %d\n",seen,solved,gSharedState.result);
        CHECK(seen == 10*(timeout+1) && solved-previous == gSharedState.result);
        if (timeout) CHECK(!gSharedState.result);
        previous = solved;
        CHECK(pc_finish_map_exit() && pc_scene_mode() == 8 && gSharedState.result == 3);
        const unsigned char *save = (const unsigned char *)&gSave;
        CHECK(save[0x8f3] == solved && save[0x8f2] == (solved == 10 ? 15 : solved));
    }
    return 0;
}
