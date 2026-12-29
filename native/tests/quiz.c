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

extern int CellAnimation_GetFrameCount(CellAnimation *);
extern int CellAnimation_GetFrame(CellAnimation *);
extern int CellAnimation_IsPlaying(CellAnimation *);
extern void G2d_RestartCellAnimation(CellAnimation *);

extern char gOv020_ResultNumberFormat[12];

static int text_bits(void) {
    TextState t={0};
    for(unsigned low=0;low<65536;low++){
        unsigned seed=low|((~low & 65535u)<<16);
        t.flags=seed;
        t.unk24=(int)seed;
        t.flags&=~TEXT_ONE_LINE;
        CHECK(t.flags==(seed&~(1u<<23)));
        t.marginRight=t.marginBottom=1;
        CHECK((unsigned)t.unk24==((seed&~0xff00u)|0x1100));
        t.marginRight=t.marginBottom=0;
        CHECK((unsigned)t.unk24==(seed&~0xff00u));
    }
    for(int round=1;round<=10;round++){
        char full[128],small[12];
        int n=snprintf(full,sizeof full,gOv020_ResultNumberFormat,round);
        CHECK(n>0 && n<12 && snprintf(small,sizeof small,gOv020_ResultNumberFormat,round)==n);
        CHECK(!strcmp(full,small));
    }
    return 0;
}

static int title_bounds(void) {
    const char *question=GameText_Get(0x6eb), *result=GameText_Get(0x6ec);
    char full[256],title[64];
    CHECK(question && result && strlen(result)<sizeof title);
    CHECK(snprintf(title,sizeof title,"%s",result)==(int)strlen(result) && !strcmp(result,title));
    for(int round=0;round<=10;round++){
        int n=snprintf(full,sizeof full,question,round);
        CHECK(n>=0 && n<64 && snprintf(title,sizeof title,question,round)==n);
        CHECK(!strcmp(full,title));
    }
    return 0;
}

static unsigned read16(const unsigned char *p) {
    return p[0] | (unsigned)p[1] << 8;
}

static unsigned read32(const unsigned char *p) {
    return read16(p) | read16(p+2) << 16;
}

/* Compare every published frame with the raw NANR translations. */
static int check_arrow(CellAnimation *arrow, const char *path) {
    PcSpriteData raw = pc_sprite_sequences(path);
    const unsigned char *b = raw.data;
    CHECK(raw.bytes >= 24 && read16(b) == 1);
    size_t seq = read32(b+4);
    CHECK(seq + 16 <= raw.bytes);
    unsigned n = read16(b+seq), format = read32(b+seq+4);
    CHECK(n && (int)n == CellAnimation_GetFrameCount(arrow));
    CHECK(format == 0x10001 || format == 0x10002);
    size_t frames = (size_t)read32(b+8) + read32(b+seq+12);
    CHECK(frames + n*8 <= raw.bytes);
    unsigned moved = 0, differences = 0;
    CellAnimation_SetActive(arrow,0);
    CHECK(!CellAnimation_IsPlaying(arrow));
    for (unsigned i = 0; i < n; ++i) {
        size_t xy = (size_t)read32(b+12) + read32(b+frames+i*8) + (format == 0x10002 ? 4 : 12);
        CHECK(xy + 4 <= raw.bytes);
        CellAnimation_SetFrame(arrow,i);
        NNS_G2dTickCellAnimation(arrow,4096);
        CHECK(CellAnimation_GetFrame(arrow) == (int)i);
        int x = (int16_t)read16(b+xy), y = (int16_t)read16(b+xy+2);
        moved += x || y;
        differences += x != arrow->x || y != arrow->y;
    }
    printf("quiz arrow %u frames, %u translated, %u mismatches\n",n,moved,differences);
    CHECK(moved && !differences);
    CellAnimation_SetFrame(arrow,n);
    CHECK(CellAnimation_GetFrame(arrow) == (int)n-1);
    G2d_RestartCellAnimation(arrow);
    CHECK(CellAnimation_IsPlaying(arrow) && !CellAnimation_GetFrame(arrow));
    Memory_FreeBlock(raw.file);
    return 0;
}

int main(int argc, char **argv) {
    CHECK(argc == 2 && card_open_eur(argv[1]) && pc_quiz_paths());
    AnimationControl control;
    memset(&control,0xa5,sizeof control);
    NNS_G2dInitAnimCtrl(&control);
    CHECK(!control.frame && !control.sequence && !control.backwards && !control.time);
    CHECK(control.active == 1 && control.speed == 4096 && !control.mode);
    for (int i = 0; i < 4; ++i) CHECK(!control.callback[i]);
    CHECK(pc_quiz_graphics());
    CHECK(!text_bits());
    for (int i = 0; i < 6; ++i) CHECK(func_02006c0c(gOv020_BgFiles[i],4,0));
    for (int i = 0; i < 2; ++i) {
        PcSpriteData sequences = pc_sprite_sequences(pc_quiz_sets[i].nanr);
        CHECK(sequences.bytes >= 2);
        CHECK(sequences.data[0] == 1 && sequences.data[1] == 0);
        Memory_FreeBlock(sequences.file);
        PcSpriteData picture = pc_sprite_picture(pc_quiz_sets[i].ncgr);
        PcSpriteData palette = pc_sprite_colors(pc_quiz_sets[i].nclr);
        CHECK(picture.bytes == (i ? 896u : 15104u) && palette.bytes == 512);
        Memory_FreeBlock(picture.file);
        Memory_FreeBlock(palette.file);
    }
    PcCellParts parts;
    PcSpriteData lower = pc_sprite_cells(pc_quiz_sets[0].ncer);
    for (int i = 0; i < 10; ++i) CHECK(pc_cell_parts(lower,i,&parts));
    Memory_FreeBlock(lower.file);
    SpriteFiles upper = pc_quiz_sets[1];
    upper.nclr = upper.ncgr = NULL;
    AnimationBank *bank;
    CellBank *cells;
    CellAnimation *arrow;
    void *loaded[2];
    pc_load_cell_set(&bank,&cells,&arrow,1,0,0,ENGINE_SUB,&upper,0,0,loaded);
    CHECK(!check_arrow(arrow,upper.nanr));
    for (int i = 0; i < 120; ++i) {
        NNS_G2dTickCellAnimation(arrow,4096);
        CHECK(pc_bank_cell(bank,arrow->cell,&parts));
    }
    SpriteSet_Free(bank,&arrow,loaded);
    CHECK(!arrow && !loaded[0] && !loaded[1]);
    DuelCardTables tables = {0};
    pc_bind_card_tables(&tables);
    gSave.language=0;
    CardData_Load(0);
    GameText_Load(0);
    CHECK(!title_bounds());
    GameText_Free();
    CardData_Free();
    for (int lang = 1; lang <= 5; ++lang) {
        gSave.language = lang;
        CardData_Load(lang);
        GameText_Load(lang);
        CHECK(!title_bounds());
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
