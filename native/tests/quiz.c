#include "game/ov020_core.h"
#include "card.h"
#include "resources.h"
#include "shop/catalog.h"
#include <stdio.h>
#include <string.h>
extern int pc_quiz_paths(void);
#define CHECK(x) do { if (!(x)) { fprintf(stderr,"quiz line %d, language %d\n",__LINE__,gSave.language); return 1; } } while (0)

int main(int argc, char **argv) {
    CHECK(argc == 2 && card_open_eur(argv[1]) && pc_quiz_paths());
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
    return 0;
}
