#include "game/scene2d.h"
#include "resources.h"
#include "card.h"
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define CHECK(x)                                                                                       \
    do {                                                                                               \
        if (!(x)) {                                                                                    \
            fprintf(stderr, "resource test line %d\n", __LINE__);                                      \
            return 1;                                                                                  \
        }                                                                                              \
    } while (0)
extern int exercise_card_tables(void);
int main(int argc, char **argv) {
    CHECK(argc == 2 && card_open());
    FILE *rom = fopen(argv[1], "rb");
    CHECK(rom && exercise_card_tables());
    unsigned char expected[0x640];
    unsigned checked = 0;
    unsigned char seen[1460] = {0};
    unsigned short Card_GetIndex(int);
    for (int id = 3999; id < 7040; id++) {
        unsigned index = Card_GetIndex(id);
        if (!index && id != 3999)
            continue;
        CHECK(index < 1460 && !seen[index]);
        seen[index] = 1;
        unsigned char *mark = (unsigned char *)&gSave + 0xf6c + index;
        *mark = 0x91;
        size_t n = index ? 0x434 : 0x640;
        CHECK(!fseek(rom, 34646016L + (index ? 0x640 + (index - 1) * 0x434 : 0), SEEK_SET));
        CHECK(fread(expected, 1, n, rom) == n);
        void *p = Card_LoadSmallPicture(id);
        CHECK(*mark == 0x93 && duel_block_length(p) == n && !memcmp(p, expected, n));
        Task_Invoke(p);
        checked++;
    }
    fclose(rom);
    CHECK(checked == 1460);
    void CardData_Free(void);
    CardData_Free();
    CHECK(!duel_live_bytes(0));
    card_begin_batch();
    void *a = File_Load("/duel2d/cursor.LZ5bg", 4, 0);
    void *b = duel_file_load("duel2d/cursor.LZ5bg", 4, 2);
    size_t n = duel_block_length(a);
    CHECK(n > 16 && n == duel_block_length(b) && a != b && !memcmp(a, b, n));
    CHECK(duel_live_bytes(0) == (int)n && duel_live_bytes(2) == (int)n);
    ((unsigned char *)a)[0] ^= 1;
    CHECK(memcmp(a, b, n));
    BackgroundLoad load;
    memset(&load, 0xff, sizeof load);
    CHECK(!GraphicsLoad_Init(&load) && !load.file && !load.layer && load.width == 32 &&
          load.height == 32);
    Task_Invoke(a);
    duel_free(b);
    card_submit();
    CHECK(!duel_live_bytes(0) && !duel_live_bytes(2));
    printf("EUR %u thumbnail reads vs ROM, marks, %zu cursor bytes, independent groups OK\n", checked,
           n);
    return 0;
}
