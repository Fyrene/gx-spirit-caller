/* Compare every EUR collection menu entry against the raw card fields.
 * No calls to the menu's filter helpers when computing expectations. */
#include "menu/menu.h"
#include "card_list.h"
#include "card.h"
#include "game/scene2d.h"
#include "card_storage.h"
#include "resources.h"
#include <stdio.h>
#include <string.h>

extern const int gCardTableLength;
#define CHECK(x) do { if (!(x)) { fprintf(stderr, "%d: %s\n", __LINE__, #x); return 1; } } while (0)

int main(int argc, char **argv) {
    CHECK(argc == 2 && card_open_eur(argv[1]));
    DuelCardTables cards = {0};
    pc_bind_card_tables(&cards);
    gSave.language = 3;
    int before = duel_live_bytes(0);
    CardData_Load(gSave.language);
    CHECK(gCardTableLength == 1460);
    CHECK(duel_block_length(cards.properties) >= 8u * gCardTableLength);
    int live = duel_live_bytes(0);
    unsigned char *marks = (unsigned char *)&gSave + 0xf6c;
    PcMenu menu = {0};
    for (int pattern = 0; pattern < 5; ++pattern) {
        for (int i = 0; i < gCardTableLength; ++i)
            marks[i] = pattern == 4 ? (unsigned char)i : pattern;
        Save saved = gSave;
        for (int mode = 75; mode <= 77; ++mode) {
            menu.mode = -mode;
            func_ov002_022ac0c0(&menu);
            CHECK(!menu.entries && menu.ids);
            int count = 0;
            for (int i = 1; i < gCardTableLength; ++i) {
                unsigned id = cards.properties[i][0] & 8191;
                CHECK(id >= 4000 && (id - 4000 + 1) * 2 <= duel_block_length(cards.indices));
                unsigned index = cards.indices[id - 4000];
                CHECK(index < (unsigned)gCardTableLength);
                unsigned fields = cards.properties[index][1];
                unsigned kind = fields & 15, attr = (fields >> 4) & 15;
                if (!(marks[index] & 3) || kind == 9) continue;
                if (mode >= 76 && (kind == 2 || kind == 3)) continue;
                if (mode == 77 && attr >= 8) continue;
                CHECK(count < data_ov002_022cdc78.count && menu.ids[count] == (int)id);
                ++count;
            }
            CHECK(count == data_ov002_022cdc78.count && !memcmp(&saved, &gSave, sizeof saved));
            printf("marks=%d mode=%d cards=%d\n", pattern, mode, count);
        }
    }
    menu.mode = -8;
    for (int count = 256; count >= 0; --count) {
        data_ov002_022cdc78.count = count;
        func_ov002_022ac0c0(&menu);
        CHECK(!menu.ids && !!menu.entries == !!count);
        for (int i = 0; i < count; ++i) CHECK(menu.entries[i] == i);
    }
    CHECK(duel_live_bytes(0) == live);
    CardData_Free();
    CHECK(duel_live_bytes(0) == before);
    return 0;
}
